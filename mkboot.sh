#!/bin/bash
# Pack the mainline kernel into a BOOT image the Samsung A11 bootloader accepts:
# header v2, board name SRPSJ30A003, DTB in the dtb section (msm-id/pmic-id only, no board-id),
# stock SEANDROIDENFORCE/SignerVer02 trailer, AVB hash footer filling the 64 MiB partition
# (the bootloader takes the image size from that footer).
set -euo pipefail; cd /mnt/mass_samsng/embedded/a11-port
# DTB must be built with DTC_FLAGS=-@: the bootloader applies the dtbo and needs /__symbols__
fdtget -l linux/arch/arm64/boot/dts/qcom/sdm450-samsung-a11q.dtb / | grep -q __symbols__ || { echo "rebuild the dtb with DTC_FLAGS=-@"; exit 1; }
CMDLINE=${CMDLINE:-"console=tty0 root=PARTLABEL=userdata rootfstype=ext4 rootwait rw loglevel=4 clk_ignore_unused pd_ignore_unused"}
OUT=${1:-out/boot-a11q-sam.img}
mkbootimg --header_version 2 --board SRPSJ30A003 --kernel ${KERNEL:-linux/arch/arm64/boot/Image.gz} --ramdisk out/empty-initrd.gz \
  --dtb linux/arch/arm64/boot/dts/qcom/sdm450-samsung-a11q.dtb --cmdline "$CMDLINE" \
  --base 0x80000000 --kernel_offset 0x00080000 --ramdisk_offset 0x04000000 --tags_offset 0x03e00000 --dtb_offset 0x03f00000 \
  --pagesize 2048 --os_version 12.0.0 --os_patch_level 2022-08 -o "$OUT"
cat out/stock-trailer.bin >> "$OUT"
python3 tools/avbtool.py add_hash_footer --image "$OUT" --partition_size 67108864 --partition_name boot --algorithm NONE
echo "built $OUT"
