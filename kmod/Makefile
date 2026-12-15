obj-m += eshield_crypto.o

KDIR ?= /lib/modules/$(shell uname -r)/build
PWD := $(shell pwd)
RESOLVE_BTFIDS ?= $(KDIR)/tools/bpf/resolve_btfids/resolve_btfids
VMLINUX_BTF ?= /sys/kernel/btf/vmlinux

all:
	$(MAKE) -C $(KDIR) M=$(PWD) modules
	@if [ -f $(VMLINUX_BTF) ]; then \
		pahole -J --btf_base $(VMLINUX_BTF) $(PWD)/eshield_crypto.ko; \
		$(RESOLVE_BTFIDS) -b $(VMLINUX_BTF) $(PWD)/eshield_crypto.ko; \
	fi

clean:
	$(MAKE) -C $(KDIR) M=$(PWD) clean
