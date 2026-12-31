# Dependencies

Everything the port needs that is **not** in git. Run the commands from the repo root on a Debian 13
(trixie) x86_64 machine, as root. Versions are the ones the port was built with.

`mkboot.sh`, `flash.sh` and the other scripts use the fixed paths `/mnt/mass_samsng/embedded/a11-port`
and `/home/a11-port`: put the repo there, symlink it, or edit the paths.

## 1. System packages
```
apt install gcc-aarch64-linux-gnu bc bison flex libssl-dev libelf-dev cpio make git curl unzip lz4 \
  device-tree-compiler python3-libfdt mkbootimg adb fastboot android-sdk-libsparse-utils e2fsprogs \
  libarchive-tools qemu-user-static binfmt-support cmake pkg-config libusb-1.0-0-dev
```
GCC 14.2.0, dtc 1.7.2, mkbootimg 34.0.5. For lk2nd only (not used in the final setup): `gcc-arm-none-eabi`.

## 2. Sources
| Folder | Upstream | Version | Our changes |
|---|---|---|---|
| `linux/` (5 GB built) | https://github.com/msm8953-mainline/linux | tag `v7.1.3-r0` | `kernel-a11q.patch` (27 commits) |
| `heimdall-src/` | https://git.sr.ht/~grimler/Heimdall | `8f3044db985f` | none |
| `lk2nd/` (optional) | https://github.com/msm8916-mainline/lk2nd | `09fb57ef0125` | `lk2nd-a11q.patch` (1 commit) |
| `lmdpdg/` (optional) | https://github.com/msm8916-mainline/linux-mdss-dsi-panel-driver-generator | `28c4df25628f` | none; generated `panel/` |

```
git clone --depth 1 --branch v7.1.3-r0 https://github.com/msm8953-mainline/linux.git linux
git -C linux switch -c a11q && git -C linux am ../kernel-a11q.patch

git clone https://git.sr.ht/~grimler/Heimdall heimdall-src
cmake -S heimdall-src -B heimdall-src/build -DDISABLE_FRONTEND=ON && cmake --build heimdall-src/build
install heimdall-src/build/bin/heimdall /usr/local/bin/
```

The Bluetooth and Wi-Fi addresses in `kernel-a11q.patch` are dummies. Put your phone's own in
`linux/arch/arm64/boot/dts/qcom/sdm450-samsung-a11q.dts` (`local-bd-address` is little endian,
`local-mac-address` is not); they are in the `sec_efs` partition: `bluetooth/bt_addr` and `wifi/.mac.info`.
After changing `linux/` or `lk2nd/`, run `./make-patches.sh`: it keeps the real addresses out of the patch.

## 3. Tools
| File | From |
|---|---|
| `tools/avbtool.py` (1.3.0) | AOSP `platform/external/avb` |
| `tools/bin/samloader` (2.2.0) | crates.io, built with Rust stable from https://rustup.rs. Only downloads the stock firmware |

```
mkdir -p tools
curl -sfL "https://android.googlesource.com/platform/external/avb/+/refs/heads/main/avbtool.py?format=TEXT" | base64 -d > tools/avbtool.py
cargo install --locked samloader --version 2.2.0 --root tools
```

## 4. Arch Linux ARM
`arch/ArchLinuxARM-aarch64-latest.tar.gz` (790 MB), used by `arch/build-rootfs.sh`. "latest" changes over time.
```
cd arch
for f in "" .sig .md5; do curl -fLO http://os.archlinuxarm.org/os/ArchLinuxARM-aarch64-latest.tar.gz$f; done
gpg --keyserver hkps://keyserver.ubuntu.com --recv-keys 68B3537F39A313B3E574D06777193F152BDBE6A6
gpg --verify ArchLinuxARM-aarch64-latest.tar.gz.sig
```
`build-rootfs.sh` also needs an `authorized_keys` file in the repo root: the SSH public keys allowed to log
in to the phone, one per line.

## 5. Stock firmware
Samsung `A115FXXU3CVI3`, region PAK (3.3 GB zip, 7.2 GB unpacked). Copyrighted, so it is not in git.
**Never flash firmware older than bootloader revision 3** (the `U3` in the name).
```
tools/bin/samloader download -m SM-A115F -r PAK -v A115FXXU3CVI3/A115FOJM3CVI3/A115FXXU3CVI3/A115FXXU3CVI3 -d firmware
unzip -d firmware firmware/SM-A115F_*.zip
```

### Files extracted from it
Everything `mkboot.sh`, `flash.sh` and the phone's `/usr/lib/firmware` need:
<!-- extract:begin -->
```
set -e
mkdir -p firmware/ex/boot dt out touch
tar -C firmware/ex -xf firmware/AP_*.tar.md5 boot.img.lz4 dtbo.img.lz4 recovery.img.lz4 vbmeta.img.lz4
tar -C firmware/ex -xf firmware/BL_*.tar.md5 NON-HLOS.bin.lz4
tar -C firmware/ex -xf firmware/CP_*.tar.md5 modem.bin.lz4
(cd firmware/ex && lz4 -dqmf --rm ./*.lz4)
unpack_bootimg --boot_img firmware/ex/boot.img --out firmware/ex/boot >/dev/null

# Stock device trees
python3 dt/split.py firmware/ex/boot/dtb firmware/ex/dtbo.img dt
fdtoverlay -i dt/dtb1.dtb -o dt/a11-merged.dtb dt/dtbo8.dtbo
for d in dt/*.dtb dt/*.dtbo; do dtc -q -I dtb -O dts -o "${d%.dtb*}.dts" "$d"; done

# Touch firmware (inside the stock kernel); boot trailer; vbmeta with verification off
python3 - <<'PY'
import gzip
image = gzip.GzipFile("firmware/ex/boot/kernel").read(0x1f973f8 + 0x20000)
open("touch/ft8615_hlt_boe.bin", "wb").write(image[0x1f973f8:])
boot = open("firmware/ex/boot.img", "rb").read()
at = boot.index(b"SEANDROIDENFORCE")
open("out/stock-trailer.bin", "wb").write(boot[at:at + 528])
vbmeta = bytearray(open("firmware/ex/vbmeta.img", "rb").read())
vbmeta[123] = 3  # flags: hashtree and verification disabled
open("out/vbmeta-disabled.img", "wb").write(vbmeta)
PY
python3 dt/mkdtbo.py out/dtbo-minimal.img
(cd "$(mktemp -d)" && echo . | cpio -o -H newc --quiet | gzip -9) > out/empty-initrd.gz

# Audio DSP, GPU and modem firmware (FAT images)
D=qcom/msm8953/samsung/a11q
mkdir -p audio-firmware/$D gpu-firmware/$D modem-firmware/$D
M=$(mktemp -d)
mount -o loop,ro firmware/ex/NON-HLOS.bin "$M"
cp "$M"/image/adsp.* audio-firmware/$D/
cp "$M"/image/a506_zap.* gpu-firmware/$D/
umount "$M"
mount -o loop,ro firmware/ex/modem.bin "$M"
cp "$M"/image/mba.mbn "$M"/image/modem.mdt "$M"/image/modem.b* modem-firmware/$D/
tar -C "$M"/image -cf - modem_pr | tar -C modem-firmware/$D -xf -   # not cp: the image lists two files twice
umount "$M"
```
<!-- extract:end -->

The Wi-Fi calibration file is in the vendor partition. This needs about 8 GB free for a moment:
<!-- vendor:begin -->
```
set -e
mkdir -p super fw
tar -xOf firmware/AP_*.tar.md5 super.img.lz4 | lz4 -dq > super/super.img
simg2img super/super.img super/super.raw && rm super/super.img
(cd super && python3 lpdump.py super.raw vendor vendor.img && rm super.raw)
debugfs -R "dump /firmware/wlan/prima/WCNSS_qcom_wlan_nv.bin fw/WCNSS_qcom_wlan_nv.bin" super/vendor.img
```
<!-- vendor:end -->

## 6. linux-firmware
Two GPU files, not from Samsung:
```
mkdir -p gpu-firmware/qcom
for f in a530_pm4.fw a530_pfp.fw; do
  curl -fL -o gpu-firmware/qcom/$f https://gitlab.com/kernel-firmware/linux-firmware/-/raw/main/qcom/$f
done
```

## 7. Packages on the phone
```
pacman -S --needed phosh squeekboard networkmanager iwd epiphany firefox ttf-nunito wtype python-pywayland \
  python-gobject libadwaita librsvg alsa-utils
```
Then copy `rootfs-overlay/` onto `/`. See README.md for the setup of each part.

## 8. Reference only (not needed to build)
- `charger/smb5.mbox`: "smb2/smb5 support" series,
  https://lore.kernel.org/all/20250619-smb2-smb5-support-v1-0-ac5dec51b6e1@linaro.org/
- `charger/ds/`: Qualcomm's downstream charger driver, from LineageOS
  `android_kernel_motorola_sdm632`, branch `lineage-18.1`, `drivers/power/supply/qcom/`.
- vmlinux-to-elf, to read the stock kernel: https://github.com/marin-m/vmlinux-to-elf

## Cannot be downloaded
`modem-backup/` (IMEI and radio calibration of this one phone). It is ignored by git on purpose: keep a
private backup somewhere else.
