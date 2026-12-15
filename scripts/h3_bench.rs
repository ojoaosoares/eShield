use std::env;
use std::net::SocketAddr;
use std::thread;
use std::time::{Duration, Instant};

use mio::net::UdpSocket;
use mio::{Events, Interest, Poll, Token};
use ring::rand::{SecureRandom, SystemRandom};

const MAX_DATAGRAM_SIZE: usize = 1350;

struct Slot {
    sock: UdpSocket,
    conn: quiche::Connection,
    h3: Option<quiche::h3::Connection>,
    req_sent: bool,
    start: Instant,
}

fn new_slot(
    token: Token,
    peer: SocketAddr,
    rng: &SystemRandom,
    cfg: &mut quiche::Config,
    poll: &Poll,
) -> Option<Slot> {
    let bind_addr: SocketAddr = "0.0.0.0:0".parse().unwrap();
    let mut sock = UdpSocket::bind(bind_addr).ok()?;
    sock.connect(peer).ok()?;
    let local = sock.local_addr().ok()?;
    poll.registry().register(&mut sock, token, Interest::READABLE).ok()?;

    let mut scid = [0u8; quiche::MAX_CONN_ID_LEN];
    rng.fill(&mut scid).ok()?;
    let scid = quiche::ConnectionId::from_ref(&scid);
    let conn = quiche::connect(None, &scid, local, peer, cfg).ok()?;

    Some(Slot {
        sock,
        conn,
        h3: None,
        req_sent: false,
        start: Instant::now(),
    })
}

fn flush_slot(slot: &mut Slot) {
    let mut out = [0u8; MAX_DATAGRAM_SIZE];
    loop {
        let (write, _) = match slot.conn.send(&mut out) {
            Ok(v) => v,
            Err(quiche::Error::Done) => break,
            Err(_) => break,
        };
        if slot.sock.send(&out[..write]).is_err() {
            break;
        }
    }
}

fn worker(peer: SocketAddr, dur: Duration, conns: usize) -> (u64, u64, Vec<u64>) {
    let rng = SystemRandom::new();
    let mut cfg = quiche::Config::new(quiche::PROTOCOL_VERSION).unwrap();
    cfg.verify_peer(false);
    cfg.set_application_protos(quiche::h3::APPLICATION_PROTOCOL).unwrap();
    cfg.set_max_idle_timeout(2000);
    cfg.set_max_recv_udp_payload_size(MAX_DATAGRAM_SIZE);
    cfg.set_max_send_udp_payload_size(MAX_DATAGRAM_SIZE);
    cfg.set_initial_max_data(1_000_000);
    cfg.set_initial_max_stream_data_bidi_local(256_000);
    cfg.set_initial_max_stream_data_bidi_remote(256_000);
    cfg.set_initial_max_stream_data_uni(256_000);
    cfg.set_initial_max_streams_bidi(16);
    cfg.set_initial_max_streams_uni(16);

    let h3_cfg = quiche::h3::Config::new().unwrap();
    let mut poll = Poll::new().unwrap();
    let mut events = Events::with_capacity(conns * 2);

    let mut slots: Vec<Option<Slot>> = Vec::with_capacity(conns);
    for i in 0..conns {
        let mut s = new_slot(Token(i), peer, &rng, &mut cfg, &poll);
        if let Some(ref mut sl) = s {
            flush_slot(sl);
        }
        slots.push(s);
    }

    let req = vec![
        quiche::h3::Header::new(b":method", b"GET"),
        quiche::h3::Header::new(b":scheme", b"https"),
        quiche::h3::Header::new(b":authority", b"eshield"),
        quiche::h3::Header::new(b":path", b"/index.html"),
        quiche::h3::Header::new(b"user-agent", b"h3_bench"),
    ];

    let deadline = Instant::now() + dur;
    let mut ok: u64 = 0;
    let mut err: u64 = 0;
    let mut lats_us: Vec<u64> = Vec::with_capacity(8192);
    let mut buf = [0u8; 65535];

    while Instant::now() < deadline {
        let _ = poll.poll(&mut events, Some(Duration::from_millis(10)));
        let now = Instant::now();

        for ev in events.iter() {
            let idx = ev.token().0;
            let mut completed = false;
            let mut failed = false;

            if let Some(ref mut sl) = slots[idx] {
                loop {
                    let len = match sl.sock.recv(&mut buf) {
                        Ok(v) => v,
                        Err(ref e) if e.kind() == std::io::ErrorKind::WouldBlock => break,
                        Err(_) => {
                            failed = true;
                            break;
                        }
                    };
                    let info = quiche::RecvInfo {
                        to: sl.sock.local_addr().unwrap(),
                        from: peer,
                    };
                    if sl.conn.recv(&mut buf[..len], info).is_err() {
                        failed = true;
                        break;
                    }
                }

                if !failed && sl.conn.is_established() {
                    if sl.h3.is_none() {
                        sl.h3 = quiche::h3::Connection::with_transport(&mut sl.conn, &h3_cfg).ok();
                    }
                    if let Some(ref mut h3) = sl.h3 {
                        if !sl.req_sent {
                            if h3.send_request(&mut sl.conn, &req, true).is_ok() {
                                sl.req_sent = true;
                            }
                        }
                        let mut body = [0u8; 4096];
                        loop {
                            match h3.poll(&mut sl.conn) {
                                Ok((sid, quiche::h3::Event::Data)) => {
                                    while h3.recv_body(&mut sl.conn, sid, &mut body).is_ok() {}
                                }
                                Ok((_, quiche::h3::Event::Finished)) => {
                                    completed = true;
                                    break;
                                }
                                Ok(_) => {}
                                Err(quiche::h3::Error::Done) => break,
                                Err(_) => {
                                    failed = true;
                                    break;
                                }
                            }
                        }
                    }
                }

                if !failed && !completed {
                    flush_slot(sl);
                }
            }

            if completed {
                if let Some(mut old) = slots[idx].take() {
                    lats_us.push(now.duration_since(old.start).as_micros() as u64);
                    let _ = poll.registry().deregister(&mut old.sock);
                }
                ok += 1;
                let mut ns = new_slot(Token(idx), peer, &rng, &mut cfg, &poll);
                if let Some(ref mut sl) = ns {
                    flush_slot(sl);
                }
                slots[idx] = ns;
            } else if failed {
                if let Some(mut old) = slots[idx].take() {
                    let _ = poll.registry().deregister(&mut old.sock);
                }
                err += 1;
                let mut ns = new_slot(Token(idx), peer, &rng, &mut cfg, &poll);
                if let Some(ref mut sl) = ns {
                    flush_slot(sl);
                }
                slots[idx] = ns;
            }
        }

        for idx in 0..conns {
            let timed_out = slots[idx]
                .as_ref()
                .map_or(false, |sl| now.duration_since(sl.start) > Duration::from_secs(1) || sl.conn.is_closed());
            if timed_out {
                if let Some(mut old) = slots[idx].take() {
                    let _ = poll.registry().deregister(&mut old.sock);
                }
                err += 1;
                let mut ns = new_slot(Token(idx), peer, &rng, &mut cfg, &poll);
                if let Some(ref mut sl) = ns {
                    flush_slot(sl);
                }
                slots[idx] = ns;
            } else if let Some(ref mut sl) = slots[idx] {
                sl.conn.on_timeout();
                flush_slot(sl);
            }
        }
    }

    (ok, err, lats_us)
}

fn main() {
    let args: Vec<String> = env::args().collect();
    if args.len() < 3 {
        eprintln!("Usage: {} <ip> <port> [duration_s] [threads] [conns_per_thread]", args[0]);
        std::process::exit(1);
    }
    let ip = &args[1];
    let port: u16 = args[2].parse().unwrap();
    let dur_s: u64 = args.get(3).and_then(|s| s.parse().ok()).unwrap_or(8);
    let threads: usize = args.get(4).and_then(|s| s.parse().ok()).unwrap_or(8);
    let conns: usize = args.get(5).and_then(|s| s.parse().ok()).unwrap_or(16);
    let peer: SocketAddr = format!("{}:{}", ip, port).parse().unwrap();

    let mut handles = Vec::with_capacity(threads);
    for _ in 0..threads {
        handles.push(thread::spawn(move || worker(peer, Duration::from_secs(dur_s), conns)));
    }

    let mut ok_tot = 0u64;
    let mut err_tot = 0u64;
    let mut all_lats = Vec::new();
    for h in handles {
        let (ok, err, lats) = h.join().unwrap();
        ok_tot += ok;
        err_tot += err;
        all_lats.extend(lats);
    }
    all_lats.sort_unstable();
    let p50 = if all_lats.is_empty() { 0.0 } else { all_lats[all_lats.len() / 2] as f64 / 1000.0 };
    let p95 = if all_lats.is_empty() { 0.0 } else { all_lats[(all_lats.len() * 95) / 100] as f64 / 1000.0 };
    let qps = ok_tot as f64 / dur_s as f64;
    println!("qps={:.1} ok={} err={} p50_ms={:.2} p95_ms={:.2}", qps, ok_tot, err_tot, p50, p95);
}
