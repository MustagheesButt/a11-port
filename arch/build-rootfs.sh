#!/bin/bash
# Build an Arch Linux ARM rootfs image for the Galaxy A11 (flashed to the userdata partition).
set -euo pipefail
cd /home/a11-port/arch
IMG=rootfs.img; MNT=$PWD/mnt
umount -R $MNT 2>/dev/null || true
rm -f $IMG; truncate -s 4G $IMG
mkfs.ext4 -q -L archroot -O ^metadata_csum_seed $IMG
mkdir -p $MNT; mount -o loop $IMG $MNT
bsdtar -xpf ArchLinuxARM-aarch64-latest.tar.gz -C $MNT
for d in proc sys dev dev/pts; do mount --bind /$d $MNT/$d; done
rm -f $MNT/etc/resolv.conf; cp -L /etc/resolv.conf $MNT/etc/resolv.conf

chroot $MNT /bin/bash -euxc '
pacman-key --init >/dev/null 2>&1
pacman-key --populate archlinuxarm >/dev/null 2>&1
pacman -Rns --noconfirm linux-aarch64 || true
echo a11 > /etc/hostname
ln -sf /usr/share/zoneinfo/UTC /etc/localtime
# root password "toor" (SSH password login enabled below); default alarm user locked
echo "root:toor" | chpasswd; passwd -l alarm
systemctl enable systemd-networkd systemd-resolved sshd
'

# fstab
cat > $MNT/etc/fstab <<F
PARTLABEL=userdata  /  ext4  rw,noatime  0 1
F

# SSH: allow root password login as well as keys
mkdir -p $MNT/etc/ssh/sshd_config.d
printf "%s\n" "# Allow root login with password (default root password: toor)" "PermitRootLogin yes" "PasswordAuthentication yes" "KbdInteractiveAuthentication no" > $MNT/etc/ssh/sshd_config.d/10-a11-root-password.conf

# SSH keys: this Mac and mpc
install -d -m700 $MNT/root/.ssh
cat /home/a11-port/authorized_keys > $MNT/root/.ssh/authorized_keys
chmod 600 $MNT/root/.ssh/authorized_keys

# USB gadget (NCM) networking
install -Dm755 /dev/stdin $MNT/usr/local/bin/usb-gadget-net <<'G'
#!/bin/sh
# Expose an NCM network interface over USB (device side 172.16.42.1).
set -e
modprobe libcomposite 2>/dev/null || true
G=/sys/kernel/config/usb_gadget/a11
[ -d $G ] && exit 0
mkdir -p $G && cd $G
echo 0x18d1 > idVendor; echo 0xd001 > idProduct
mkdir -p strings/0x409
echo "Samsung" > strings/0x409/manufacturer
echo "Galaxy A11 (Arch)" > strings/0x409/product
echo "a11q" > strings/0x409/serialnumber
mkdir -p configs/c.1/strings/0x409 functions/ncm.usb0
echo "NCM" > configs/c.1/strings/0x409/configuration
ln -s functions/ncm.usb0 configs/c.1/
for i in $(seq 1 30); do UDC=$(ls /sys/class/udc | head -1); [ -n "$UDC" ] && break; sleep 1; done
echo "$UDC" > UDC
G
cat > $MNT/etc/systemd/system/usb-gadget-net.service <<'S'
[Unit]
Description=USB NCM network gadget
After=systemd-modules-load.service sys-kernel-config.mount
Before=network.target
[Service]
Type=oneshot
RemainAfterExit=yes
ExecStart=/usr/local/bin/usb-gadget-net
[Install]
WantedBy=multi-user.target
S
cat > $MNT/etc/systemd/network/10-usb0.network <<'N'
[Match]
Name=usb0
[Network]
Address=172.16.42.1/24
DHCPServer=yes
[DHCPServer]
PoolOffset=2
PoolSize=10
EmitDNS=no
EmitRouter=no
N
ln -sf /etc/systemd/system/usb-gadget-net.service $MNT/etc/systemd/system/multi-user.target.wants/usb-gadget-net.service

# grow the filesystem to the whole userdata partition on first boot
cat > $MNT/etc/systemd/system/grow-rootfs.service <<'R'
[Unit]
Description=Grow root filesystem to fill userdata
ConditionPathExists=!/var/lib/grow-rootfs.done
[Service]
Type=oneshot
ExecStart=/usr/bin/resize2fs /dev/disk/by-partlabel/userdata
ExecStartPost=/usr/bin/touch /var/lib/grow-rootfs.done
[Install]
WantedBy=multi-user.target
R
ln -sf /etc/systemd/system/grow-rootfs.service $MNT/etc/systemd/system/multi-user.target.wants/grow-rootfs.service

# keep logs across reboots for debugging
mkdir -p $MNT/var/log/journal

rm -f $MNT/etc/resolv.conf; ln -sf /run/systemd/resolve/stub-resolv.conf $MNT/etc/resolv.conf
for p in $(ls -l /proc/*/root 2>/dev/null | grep "$MNT" | sed -E "s|.*/proc/([0-9]+)/root.*|\1|"); do kill $p; done; sleep 2
sync; umount -R $MNT
e2fsck -fy $IMG >/dev/null || true
echo "rootfs ok: $(du -h --apparent-size $IMG | cut -f1) apparent, $(du -h $IMG | cut -f1) used"
