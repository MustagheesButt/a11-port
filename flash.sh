#!/bin/bash
# Galaxy A11 (SM-A115F) Arch Linux flashing helper. Run on mpc as root, in this order:
#   ./flash.sh lk2nd    Download mode, bootloader UNLOCKED: lk2nd -> BOOT, minimal dtbo -> DTBO(+BAK), vbmeta with checks off -> VBMETA(+BAK)
#   ./flash.sh rootfs   lk2nd fastboot: Arch image -> userdata
#   ./flash.sh try      lk2nd fastboot: boot the kernel once over USB (nothing written)
#   ./flash.sh install  lk2nd fastboot: write the kernel after lk2nd in BOOT and reboot into Arch
#   ./flash.sh direct   Download mode, no lk2nd: Arch image -> USERDATA, mainline kernel (header v2) -> BOOT
#   ./flash.sh kernel   Download mode: only the mainline kernel -> BOOT (after a rebuild)
#   ./flash.sh restore  Download mode: stock boot/dtbo/vbmeta back (Android boots; userdata must be wiped by recovery)
set -euo pipefail
cd /mnt/mass_samsng/embedded/a11-port
OUT=out; STOCK=firmware/ex
need_fastboot() { fastboot devices | grep -q . || { echo "no fastboot device: hold Volume Down while powering on to enter lk2nd"; exit 1; }; }
case "${1:-}" in
  lk2nd)
    heimdall detect
    heimdall flash --BOOT $OUT/lk2nd.img --DTBO $OUT/dtbo-minimal.img --DTBOBAK $OUT/dtbo-minimal.img \
                   --VBMETA $OUT/vbmeta-disabled.img --VBMETABAK $OUT/vbmeta-disabled.img ;;
  rootfs)  need_fastboot; fastboot flash userdata arch/rootfs.img ;;
  try)     need_fastboot; fastboot boot $OUT/boot-a11q.img ;;
  install) need_fastboot; fastboot flash boot $OUT/boot-a11q.img; fastboot reboot ;;
  direct)
    heimdall detect
    heimdall flash --USERDATA arch/rootfs.img --BOOT $OUT/boot-a11q-sam.img ;;
  kernel)
    heimdall detect
    heimdall flash --BOOT $OUT/boot-a11q-sam.img ;;
  restore)
    heimdall detect
    heimdall flash --BOOT $STOCK/boot.img --DTBO $STOCK/dtbo.img --DTBOBAK $STOCK/dtbo.img \
                   --VBMETA $STOCK/vbmeta.img --VBMETABAK $STOCK/vbmeta.img ;;
  *) sed -n '2,10p' "$0"; exit 1 ;;
esac
