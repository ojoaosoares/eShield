CLANG ?= clang
BPFTOOL ?= bpftool
ARCH := $(shell uname -m | sed 's/x86_64/x86/' | sed 's/aarch64/arm64/')

BPF_CFLAGS := -g -O2 -target bpf -mcpu=v3 -D__TARGET_ARCH_$(ARCH) \
	-I/usr/include/$(shell uname -m)-linux-gnu -I./include

USER_CFLAGS := -O2 -Wall -Wextra -I./include
USER_LDFLAGS := -lbpf -lelf -lz -lpthread

all: dirs include/eshield_xdp.skel.h include/afxdp_redirect_xdp.skel.h bin/eshield bin/afxdp_retry_proxy

dirs:
	@mkdir -p obj bin include

obj/eshield_xdp.o: src/eshield_xdp.c include/eshield.h
	$(CLANG) $(BPF_CFLAGS) -c $< -o $@

include/eshield_xdp.skel.h: obj/eshield_xdp.o
	$(BPFTOOL) gen skeleton $< name eshield_xdp > $@

bin/eshield: src/eshield_user.c include/eshield_xdp.skel.h include/eshield.h
	$(CLANG) $(USER_CFLAGS) $< -o $@ $(USER_LDFLAGS)

obj/afxdp_redirect_xdp.o: src/afxdp_redirect_xdp.c
	$(CLANG) $(BPF_CFLAGS) -c $< -o $@

include/afxdp_redirect_xdp.skel.h: obj/afxdp_redirect_xdp.o
	$(BPFTOOL) gen skeleton $< name afxdp_redirect_xdp > $@

bin/afxdp_retry_proxy: backend/afxdp_retry_proxy.c include/afxdp_redirect_xdp.skel.h include/eshield.h
	$(CLANG) $(USER_CFLAGS) $< -o $@ $(USER_LDFLAGS) -lxdp -lcrypto

kmod:
	$(MAKE) -C kmod

clean:
	rm -rf obj bin include/*.skel.h
	$(MAKE) -C kmod clean

.PHONY: all dirs kmod clean
