# SPDX-License-Identifier: GPL-2.0-only
#
# OPLUS vendor kernel modules.
#
# The OPLUS vendor tree (vendor/oplus) is a separate source drop and is NOT
# part of this port.  When it is present, replace this file with the real
# vendor/Makefile so that its subdirectories are built.

ifneq ($(wildcard $(srctree)/vendor/oplus/kernel),)

subdir-ccflags-y += -I$(srctree)/vendor
subdir-ccflags-y += -I$(srctree)/vendor/oplus/kernel
subdir-ccflags-y += -I$(srctree)/vendor/oplus/kernel/boot/include

obj-y += oplus/kernel/audio/
obj-y += oplus/kernel/bluetooth/
obj-y += oplus/kernel/boot/
obj-y += oplus/kernel/charger/
obj-y += oplus/kernel/cpu/
obj-y += oplus/kernel/device_info/
obj-y += oplus/kernel/dfr/
obj-y += oplus/kernel/dft/
obj-y += oplus/kernel/graphics/
obj-y += oplus/kernel/hans/
obj-y += oplus/kernel/ipc/
obj-y += oplus/kernel/mm/
obj-y += oplus/kernel/multimedia/
obj-y += oplus/kernel/network/
obj-y += oplus/kernel/patch/
obj-y += oplus/kernel/power/
obj-y += oplus/kernel/secureguard/
obj-y += oplus/kernel/storage/
obj-y += oplus/kernel/synchronize/
obj-y += oplus/kernel/touchpanel/
obj-y += oplus/kernel/tp/
obj-y += oplus/kernel/vibrator/
obj-y += oplus/kernel/camera/
obj-y += oplus/kernel/fan/
obj-y += oplus/kernel/nfc/

endif
