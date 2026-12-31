#!/bin/bash
# flash one BOOT image, then report whether the bootloader bounced back to Download mode
cd /mnt/mass_samsng/embedded/a11-port; heimdall flash --BOOT "$1" 2>&1 | tail -1; sleep 5
for i in $(seq 1 25); do sleep 2; I=$(ip -br link | grep -E "usb|enx"); [ -n "$I" ] && { echo "USBNET: $I"; exit 0; }
  fastboot devices | grep -q . && { echo FASTBOOT; exit 0; }; done
lsusb | grep -q 04e8:685d && echo "BOUNCED to Download mode" || echo "LEFT Download mode (not bounced)"
