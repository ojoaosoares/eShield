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
		if [ -f $(PWD)/eshield_crypto.ko.BTF ]; then \
			objcopy --update-section .BTF=$(PWD)/eshield_crypto.ko.BTF --update-section .BTF_ids=$(PWD)/eshield_crypto.ko.BTF_ids $(PWD)/eshield_crypto.ko; \
			rm -f $(PWD)/eshield_crypto.ko.BTF_ids $(PWD)/eshield_crypto.ko.BTF; \
		fi; \
	fi

clean:
	$(MAKE) -C $(KDIR) M=$(PWD) clean
