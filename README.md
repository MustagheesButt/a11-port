# Galaxy A11 (SM-A115F, a11q): native Arch Linux port

**Status (2026-12-09): Arch Linux ARM boots natively with display, touch, GPU acceleration, audio (speaker, earpiece, mic), the modem (LTE registration and mobile data), charging with a battery gauge and temperature limits, CPU frequency scaling (652.8 MHz-1.8 GHz), Wi-Fi, Bluetooth and USB
(device and host), and the Phosh phone desktop.**
Mainline kernel 7.1.3 is booted directly by the stock Samsung bootloader (no lk2nd). The screen shows
Phosh (tty1 keeps a text console), Wi-Fi works (2.4 GHz), SSH works over USB or Wi-Fi, and
`reboot download` goes straight to Download mode for reflashing. With Phosh idle, about 1.2 GB of 1.76 GB RAM
is available (1.45 GB without it).

Work folder on mpc: /mnt/mass_samsng/embedded/a11-port (root), with a symlink at /home/a11-port. Phone USB is attached to mpc.

Bootloader binary revision is 3: **never flash stock firmware older than revision 3**.

Large downloads, firmware and build output are not in git: see [DEPENDENCIES.md](DEPENDENCIES.md).

## Layout
| Path | What |
|---|---|
| firmware/ | Official A115FXXU3CVI3 (PAK) firmware; `ex/` has the stock boot, dtbo, vbmeta, recovery, NON-HLOS and modem images (used by `flash.sh restore`); `a11.pit.txt` is the partition table |
| dt/ | Stock DTs split out (`dtb1` = SDM450+PMI632 base, `dtbo8` = MP1 board), merged `a11-merged.dts`, bootloader log `lk-log.txt`, stock cmdline |
| linux/ | msm8953-mainline 7.1.3, branch `a11q`. All 27 port commits are in `kernel-a11q.patch` here (`git am` onto tag `v7.1.3-r0`) |
| lk2nd/ | lk2nd with an `sdm450-samsung-a11q` entry. Not used: the stock bootloader would not start it (see below) |
| touch/ | FocalTech FT8615 touch driver source (`focaltech-ft8615.c`, also in the kernel patch), its firmware `ft8615_hlt_boe.bin` (from the stock kernel), and `fts_proto.py`, the userspace prototype used to work out the protocol |
| gpu-firmware/ | Files for `/usr/lib/firmware`: `qcom/a530_pm4.fw` and `a530_pfp.fw` (from linux-firmware) and the zap shader `qcom/msm8953/samsung/a11q/a506_zap.*` (from NON-HLOS) |
| audio-firmware/ | Files for `/usr/lib/firmware`: the ADSP firmware `qcom/msm8953/samsung/a11q/adsp.mdt` (+ `.b00`-`.b14`), signed for this phone, from NON-HLOS |
| modem-firmware/ | Files for `/usr/lib/firmware`: `qcom/msm8953/samsung/a11q/mba.mbn`, `modem.mdt` (+ `.bNN`) and `modem_pr/` (carrier configs), from the stock **modem** partition image (`firmware/ex/modem.bin`, FAT) |
| modem-backup/ | Raw copies of `modemst1`, `modemst2`, `fsg`, `fsc`, `efs`, `sec_efs` and `persist`, taken before the modem first ran under Linux (`SHA256SUMS` inside). They hold the IMEI and RF calibration: keep them private |
| lpdump.py | Lists the dynamic partitions in an unsparsed `super.img` and extracts one (used to get `vendor.img`; mpc keeps it in `/home/a11-port/super/`) |
| panel/ | Generated mainline panel drivers for all A11 panel variants; ours is `boe_ft8165_720p_video`. The final driver is in `panel-boe-ft8165/` here and in the kernel patch |
| arch/ | Arch Linux ARM tarball (signature verified), `build-rootfs.sh`, `rootfs.img` (4 GB ext4, grows to the whole partition on first boot). The phone's rootfs has moved on since (packages, config below) |
| rootfs-overlay/ | Files added to the phone's rootfs by hand: iwd `main.conf`, module list, USB link watchdog, audio routing (`a11-audio`, its boot service, `tone_level.py`, `mbhcpoll.sh`), `a11-mobile-data`, power-key display toggle (`a11-powerkey`, its service, a logind drop-in), Phosh setup (see "Desktop: Phosh") |
| out/ | `boot-a11q-sam.img` (what runs now), `dtbo-minimal.img`, `vbmeta-disabled.img`, `stock-trailer.bin`; checksums in `SHA256SUMS` |
| mkboot.sh | Packs the kernel into a BOOT image the Samsung bootloader accepts |
| flash.sh | `direct` (rootfs + kernel), `kernel` (kernel only), `restore` (stock boot/dtbo/vbmeta). Older lk2nd stages are kept but unused |

## Rebuilding and flashing the kernel
```
cd /home/a11-port/linux
export ARCH=arm64 CROSS_COMPILE=aarch64-linux-gnu-
make defconfig msm8953.config a11q.config
make -j$(nproc) DTC_FLAGS=-@ Image.gz modules qcom/sdm450-samsung-a11q.dtb
cd .. && ./mkboot.sh
ssh root@172.16.42.1 systemctl reboot --reboot-argument=download   # or: reboot download
./flash.sh kernel
```
If modules change, install them into the phone over SSH (`make INSTALL_MOD_PATH=… modules_install`,
copy `lib/modules/7.1.3-a11q+`, run `depmod`). A change to core kernel structures (for example a new
LSM) needs all modules reinstalled.

## What the Samsung bootloader needs (all learned the hard way)
- **Image format**: Android boot header v2, board name `SRPSJ30A003`, DTB in the v2 dtb section,
  then `SEANDROIDENFORCE` plus the stock 0x200-byte `SignerVer02` trailer, then an AVB hash footer
  filling the 64 MiB partition. The bootloader takes the image size from the AVB footer. The signature
  itself is not checked on an unlocked phone. `mkboot.sh` does all of this.
- **DTB must have `__symbols__`** (`DTC_FLAGS=-@`). The bootloader always applies the dtbo overlay,
  and the overlay merge aborts (back to Download mode) without symbols.
- **DTB matching**: msm-id 338 + pmic-id `<0x10016 0x25 0 0>`, no board-id (like the stock DTBs).
- **Forced kernel command line** (`CONFIG_CMDLINE_FORCE`): the bootloader appends `root=/dev/mmcblk0p0`,
  which would leave the kernel waiting for a root device forever.
- **Download mode by reboot**: PMIC PON reset reason `0x15` (`mode-download` on `pm8953_pon`). Found in
  the stock kernel's `sec_debug` restart table (symbols recovered with vmlinux-to-elf, in
  `/opt/vmlinux-to-elf` on mpc).
- lk2nd (32-bit) was never started by this bootloader; booting the kernel directly works, so lk2nd was dropped.

## Kernel/DT fixes needed for this phone
- **CPU clock mux needs XO as a source**: the bootloader leaves CPUs 4-7 running from XO (19.2 MHz).
  Mainline's `apcs-msm8953` didn't know XO, so it could never move them off it. See "CPU frequency
  scaling" below. (During early bring-up `apcscc` was disabled because its probe seemed to reset the
  phone; that doesn't happen with the current tree.)
- **`gpio-reserved-ranges = <12 4>, <97 3>, <135 4>`** on TLMM: TrustZone owns those pins
  (fingerprint SPI and other secure buses). Touching them causes a synchronous external abort and a reset.
- **Regulator s3 as a range (984-1240 mV)**: stock's fixed 1.225 V is not a valid hfsmps step, and one
  invalid rail makes the whole RPM regulator block fail, which takes eMMC and USB down with it.
- Watchdog, sec_debug and ramoops (0x9fb00000, read after a crash in `/sys/fs/pstore`) nodes added.
- Kernel command line: `console=tty0 … loglevel=4 clk_ignore_unused pd_ignore_unused`. Only warnings
  reach the screen; everything is in `journalctl -k`.

## Display (works)
- BOE FT8165 720x1560 video-mode panel on DSI0, 3 lanes, reset GPIO 61, TE GPIO 24.
  Driver `panel-boe-ft8165` (generated from the vendor DT, plus `vdd` = L17 2.85 V and `vddio` = L6 1.8 V).
- Backlight is set over DSI (DCS), 0-4095: `/sys/class/backlight/1a94000.dsi.0/brightness`.
- The panel's +/-5.5 V bias comes from the PMI632 LCDB, which has no mainline driver. The bootloader
  turns it on and nothing turns it off, so it stays on even when the screen blanks.
- simpledrm shows boot messages until the msm driver takes over (about 27 s in).

## Touch (works)
- FocalTech FT8615, the touch half of the display driver IC. It sits on BLSP1 QUP3 SPI (`spi_3`, GPIO 8-11),
  with reset on GPIO 64 and interrupt on GPIO 65. It needs **SPI mode 1**. The stock DT says chip select 1,
  but only CS0 (GPIO 10) is routed, and the chip answers the same on either.
- The chip has no flash. The driver (`focaltech-ft8615`, written for this port) uploads `focaltech/ft8615_hlt_boe.bin`
  (59 KB of RAM code) into it at every start: reset, boot handshake (boot ID 0x8719), 4 KB packets, a checksum
  compare, then a start command. That takes about 0.3 s.
- Up to 10 fingers, standard multitouch (`/dev/input/event*`, "FocalTech FT8615 Touchscreen"); X 0-719, Y 0-1559.
- The controller shares power and reset with the panel, so the driver follows the panel (`panel = <&panel>` in
  the DT). It reloads the firmware when the panel is enabled. A crashed firmware (a frame of 0xEF bytes) also
  triggers a reload.
- **Double tap to wake** (works, on by default). When the panel is being disabled the driver puts the firmware
  into gesture mode as the stock driver does (registers 0xd1, 0xd2, 0xd5-0xd8 = 0xff, then 0xd0 = 1). In
  gesture mode the IRQ handler reads the touch frame, then register 0xd3: 0x24 there is a double tap (the
  finger lifting reads 0). A double tap sends KEY_POWER on a separate input device, "FocalTech FT8615
  Gestures", at most once every 2 s; Phosh turns the screen on for it.
- For that the panel must keep power while off: it now gets only display-off and sleep-in, with supplies and
  reset left alone, and is reset and initialised again when it comes back. With the screen off the whole phone
  draws about 67 mA either way (no suspend yet), so keeping the panel powered costs nothing measurable.
- Switches (both `Y` by default): `/sys/module/focaltech_ft8615/parameters/wake_gesture` (double tap) and
  `/sys/module/panel_boe_ft8165/parameters/keep_powered` (panel asleep instead of off). `keep_powered=N` brings
  back the full power-off with the vendor deep-standby sequence, and with it no double tap.
- The firmware comes from the stock kernel image: 12 panel variants are built in, and ours is the HLT-BOE one
  (vendor 0x80). Install it to `/lib/firmware/focaltech/ft8615_hlt_boe.bin`.
- Protocol notes, all recovered from the stock kernel: see the comment at the top of the driver.

## Power key
- A short press of the power key turns the display off or on. `a11-powerkey.service` reads the PMIC power
  key (`pm8941_pwrkey`) and writes `/sys/class/graphics/fb0/blank`; blanking powers the DSI panel down and
  the touch controller follows it (its firmware reloads when the panel comes back on).
- The service grabs the key device exclusively (`EVIOCGRAB`). Without that the console's keyboard handler
  also gets the key, and the release event unblanks the console a moment after the press blanked it.
- systemd-logind would power the phone off on that key, so `/etc/systemd/logind.conf.d/a11-powerkey.conf`
  sets `HandlePowerKey=ignore`. To power off without SSH: hold Power + Volume Down about 10 s (a hardware
  reset, not a clean shutdown).
- The volume keys go to the console too, so pressing one also wakes the display.
- While Phosh runs, `phosh.service` stops `a11-powerkey` (`Conflicts=`) and Phosh handles the key itself.
  A double tap on the dark screen also wakes it (see Touch).

## GPU (works)
- Adreno 506 with Mesa freedreno (`mesa` package): OpenGL ES 3.1 and OpenGL 3.1, renderer "FD506".
  `eglinfo -B -p gbm` shows it.
- Firmware: `qcom/a530_pm4.fw` and `qcom/a530_pfp.fw` from **linux-firmware**, and the zap shader
  `qcom/msm8953/samsung/a11q/a506_zap.mdt` (+ `.b00`-`.b02`), which is signed for this phone and ships in
  NON-HLOS (`image/`). The DT points `gpu_zap_shader` at it. Copies of all of these are in `gpu-firmware/`.
- Do not use the a530 microcode from Samsung's vendor partition: with it, every frame makes the GPU read
  address 0 (IOMMU faults) and it runs about a third slower. The Samsung copies are kept on the phone in
  `qcom/msm8953/samsung/a11q/vendor-a530/` only for reference.
- GPU frequency scales 19.2-600 MHz (devfreq, `simple_ondemand`).
- glmark2 (`glmark2-es2-drm --off-screen`, 720x1560): score 134, no faults or hangs. Simple scenes run at
  150-220 FPS. `refract` is the weak spot at 3 FPS, and the CPU is idle during it, so it's a slow GPU path
  in Mesa for that scene, not a CPU limit.

## Audio (works: speaker, earpiece, main mic)
- QDSP6 stack: the ADSP (`&lpass`, firmware `qcom/msm8953/samsung/a11q/adsp.mdt` from NON-HLOS, copies in
  `audio-firmware/`) runs the audio DSP; the codec is the PM8953's built-in analog codec (`&wcd_codec`) plus
  the msm8916-style digital codec. Card name `samsung-a11`.
- **Speaker**: driven by the PMIC's own class-D output (RX3 -> SPK). No external amp: the stock DT lists
  TAS2562 and AW882xx on `i2c@78b6000` and an AW87359 on `i2c@7af5000`, but nothing answers on either bus
  (the first doesn't even have powered pull-ups). The vendor partition is shared with other SKUs that do
  have them; this phone uses the plain `mixer_paths_mtp.xml` routes.
- **Earpiece**: EAR (RX1 -> RDAC2 -> EAR_S). **Headphones**: HPHL/HPHR. **Main mic**: ADC1 -> DEC1.
  **Headset mic**: ADC2 (INP2) -> DEC1, biased from the internal MICBIAS2 as in the stock tree (the
  mainline default, External2, picks up about 5 dB less).
  Playback goes out on Primary MI2S (`hw:0,0`, MultiMedia1); capture comes in on **Tertiary** MI2S
  (`hw:0,1`, MultiMedia2).
- `a11-audio speaker|earpiece|headphones|off` and `a11-audio mic main|headset|off` set the routes;
  `a11-audio.service` picks speaker + main mic at boot. Example: `speaker-test -D hw:0,0 -c2 -t sine`,
  `arecord -D hw:0,1 -c1 -r48000 -f S16_LE x.wav`.
- Tested with a loopback (speaker plays 1 kHz, main mic records, `tone_level.py` measures it): speaker
  tone 42 dB above the silent baseline, earpiece about 12 dB above it (it's at the other end of the phone).
  Headphones: with the speaker off, the main mic still hears earbud playback 23 dB above baseline. Headset
  mic: hears the phone's speaker 48 dB above its silent level.
- Headset mic idle noise: a steady ultrasonic tone near 23 kHz (RMS about 780). It's inaudible and goes away
  in any resampling to speech rates; the main mic doesn't have it.
- Jack detection: inserting headphones is detected (`Headphone Jack` on). The driver decides whether there's
  a mic only at the moment of insertion (it looks for a button-0 press and release just before it), so a
  headset already plugged in at boot reads as headphones. GPIO 63 (stock's CTIA/OMTP switch) makes no
  difference on this board.
- Tested with a headset whose only button (mute) is broken: replugging it is detected, but it still reads as
  headphones, and the codec saw no button events (`MBHC_RESULT_1` stayed 0, press/release IRQs never
  fired). With a dead button that proves nothing either way, so retest mic detection and buttons with a
  working headset. Stock does detection with the mic bias on (`qcom,msm-hs-micbias-type = "internal"`);
  mainline uses the 100 uA current source unless MICBIAS2 happens to be on at insertion, which is the next
  thing to look at if a good headset also fails. `mbhcpoll.sh` (in `rootfs-overlay/`) logs the detect
  registers for this.
- Not tested yet: mic detection and buttons with a working headset, and Bluetooth audio. PipeWire came in
  with Phosh and doesn't play yet (see "Desktop: Phosh"); there's no UCM profile for this card, so routes are set by hand.

## Modem (works: LTE registration, mobile data)
- MPSS remoteproc (`&mpss`) boots `mba.mbn` then `modem.mdt` from `qcom/msm8953/samsung/a11q/` (copies in
  `modem-firmware/`). Samsung keeps these in the **modem** partition, not in NON-HLOS. Firmware
  MPSS.TA.3.0 (Jun 2021). The memory layout in msm8953.dtsi already fits the stock one.
- Userspace: `rmtfs` (`rmtfs-git`) serves the modem's NV partitions; `qrtr-git`, `libqmi`, `modemmanager`.
  These come from Arch Linux ARM's own `[aur]` and `[extra]` repos. The protection-domain mapper is in the
  kernel (`QCOM_PD_MAPPER`), and this modem doesn't use TFTP, so no `pd-mapper`/`tqftpserv`.
- **rmtfs runs read-only** (`-r`, the package default): the modem's NV writes stay in RAM and are lost on
  reboot. That's safe and works. To make them persist, drop `-r` from `rmtfs.service`. The partitions
  were backed up first (`modem-backup/`), so they can be restored from mpc.
- Control: all QMI services over QRTR (`qmicli -d qrtr://0 ...`); ModemManager uses the `qcom-soc` plugin.
  Data: **IPA v2.6 lite** (`CONFIG_QCOM_IPA2_LITE`, interface `rmnet_ipa0`; stock uses IPA too, not
  BAM-DMUX). ModemManager adds a QMAP mux link (`qmapmux0.0`) on top.
- Tested: SIM 1 ready (slot 2 empty), IMEI reads back, registered on LTE (Jazz/Mobilink, home, signal
  about 70%, RSRP -103 dBm). Data: DNS and HTTP over LTE work, ping to 8.8.8.8 about 160 ms (1.1.1.1 doesn't
  answer pings on this network). SMS storage on the SIM is readable.
- `a11-mobile-data up [apn]` enables the modem, connects (APN defaults to the network's, here
  `jazz.mobilinkworld.com`) and sets up the interface, a default route with metric 700 (so Wi-Fi still
  wins) and DNS through systemd-resolved. `a11-mobile-data down` disconnects; `status` shows signal.
  Data is not brought up at boot.
- Known issue: ModemManager 1.24.2 crashed (SIGSEGV) once on a disconnect followed straight by a reconnect;
  systemd restarts it and it finds the modem again.
- Not tested yet: receiving and sending SMS, voice calls (calls also need the voice audio path through the
  ADSP), VoLTE, GPS, the second SIM slot.

## CPU frequency scaling (works)
- **What the bootloader leaves**: CPUs 0-3 run at 800 MHz from GPLL0, CPUs 4-7 from XO at **19.2 MHz**,
  the CCI at 400 MHz from GPLL0, and the APCS CPU PLL is off. The APC rail (pm8953 s5) is at 870 mV. So
  before this fix, half the cores ran about 40x slower than the other half (a shell loop took 53 s on
  CPU 4 vs 1.1 s on CPU 0). Read the registers with `/dev/mem`: CPU0 mux at `0x0b111050`, CPU4 mux at
  `0x0b011050`, CCI at `0x0b1d1050`, PLL at `0x0b116000`.
- **Fix**: XO added to the mux parents in `apcs-msm8953` (`clk: qcom: apcs-msm8953: accept XO ...`), and
  `apcscc` enabled again. At boot the DT's assigned rates move both clusters (748.8 MHz) and the CCI
  (299.52 MHz) onto the APCS PLL, then `qcom-cpufreq-nvmem` + `cpufreq-dt` + CPR (`cpr4pd`) take over.
  One cpufreq policy covers all 8 cores, since msm8953 has one CPU PLL; governor `schedutil`.
- **Steps (speed bin 6, CPR open-loop voltages)**: 652.8 MHz 650 mV, 844.8 MHz 665 mV, 1036.8 MHz 680 mV,
  1228.8 MHz 705 mV, 1420.8 MHz 730 mV, 1612.8 MHz 750 mV, 1804.8 MHz 830 mV. Stock's table for this bin
  also tops out at 1804.8 MHz.
- **Thermal**: each CPU's tsens zone throttles at 80 C (passive) and shuts down at 100 C (msm8953.dtsi).
  With all 8 cores loaded for 4.5 minutes at 1.8 GHz the hottest core reached 67 C, so it never throttled.
- Tested: 3 cold boots (SSH up after about 30 s instead of 90-140 s); the shell loop takes 0.46 s on CPU 0 and
  0.44 s on CPU 4; the 4.5-minute stress run had no errors; idle drops to 652.8 MHz / 650 mV.

## Charging and battery (works)
- **Charger**: the PMI632 SMB5 charger, driven by `qcom_smbx` with PMI632 support added
  (`CONFIG_CHARGER_QCOM_SMB2`, supply `pmi632-charger`). Mainline only knew the older SMB2 (pmi8998,
  pm660); SMB5 keeps the register blocks but moves some status bits and uses 50 mA / 10 mV steps.
  Values from the vendor `smb5-reg.h` and `qpnp-smb5.c` (Motorola sdm632 kernel). Type-C stays with
  the existing `qcom_pmic_tcpm` driver.
- **Limits**: float voltage 4.4 V, charge current up to 2.7 A, input 500 mA from a computer (SDP),
  1.5 A from a wall charger (DCP/CDP, then AICL backs off if the charger sags). A charger with open data
  lines is treated as a 500 mA port, like stock. With no fast-charge protocol the input limit, not the
  2.7 A, is what caps charging (about 1.25 A into the battery on a wall charger).
- **Battery temperature**: the thermistor (ADC5 channel `bat_therm`, 100 kohm internal pull-up) is a
  10 kohm, B 3380 NTC per the stock battery profile; mainline's 100 kohm table read 81 C for a 24 C
  battery. The gauge converts it with the beta equation and reports `temp` and `health`. It sets the
  charger's `constant_charge_current`/`_voltage` from the stock JEITA table:

  | Battery temperature | Charging | `health` |
  |---|---|---|
  | below 0 C | stopped | Cold |
  | 0-12 C | 0.4 A, 4.4 V | Cool |
  | 12-45 C | 2.7 A, 4.4 V | Good |
  | 45-50 C | 1.4 A, 4.2 V | Warm |
  | above 50 C | stopped | Overheat |

  Stock charges at 1.2 A from 5 to 12 C; with only one cool range, the lower 0.4 A is used. Moving back
  towards normal needs 1 C of margin. While charging is stopped the charger still powers the phone.
  The limits are in the battery node (`operating-range-celsius`, `alert-celsius`, and new
  `alert-{low,high}-temp-charge-{current-microamp,voltage-microvolt}` properties read by the core).
  The charger's own hardware hot and cold cut-offs stay on as a backstop.
- **Battery gauge**: new driver `qcom_pmi632_qg` (`CONFIG_BATTERY_QCOM_PMI632_QG`, supply
  `pmi632-battery`). The PMI632 QG block measures battery voltage and current by itself
  (194.637 uV and 152.588 uA per step). The driver reports them, and counts charge from a starting
  point taken from the open-circuit voltage (measured voltage minus current x 0.2 ohm) and the stock
  OCV table. When the charger reports full, it sets 100%. After a resume it starts over from the voltage.
- **Battery**: 4000 mAh ATL cell. Its 150 kohm ID resistor (`bat_id` reads 1.129 V on a 100 kohm pull-up to
  1.875 V) picks the "ATL 4000mAH" profile out of six in the stock DT; the 25 C OCV curve in the DT comes from that profile.
- Tested: on mpc's USB port it charges at about +330 mA; with the input suspended it drains about
  -145 mA, and status, voltage and current all follow. Starting capacity from the voltage was 41%.
  On a wall charger it is detected as DCP, the input limit goes to 1.5 A and the battery takes a
  steady 1.2-1.3 A; the gauge rose 52% to 54% in 5 minutes (about 100 mAh, matching the current).
  Plugging back into the PC drops it to SDP and 500 mA again. No kernel warnings.
  Temperature: reads 24.3 C at room temperature (charger die sensor 25.6 C). Every range was checked
  with a test build that offsets the reading: the current, voltage, status and health switched as in
  the table, and the 1 C margin held at 44.4 C and 12.3 C.
- Not tested yet: a full charge to 100%, gauge drift over a whole discharge, charging while powered
  off, and a really cold or hot battery (only simulated). `CURRENT_NOW` on `pmi632-charger` is the raw `usb_in_i` ADC
  value and is not scaled to mA.

## Bluetooth (works)
- Same WCNSS chip as Wi-Fi, driver `btqcomsmd`; BlueZ (`bluez`, `bluez-utils`, `bluetooth.service` enabled).
- The controller has no address of its own and stays "unconfigured" without one. The factory address is in
  Samsung's /efs, which is the **sec_efs** partition (`mmcblk0p48`): `bluetooth/bt_addr` = xx:xx:xx:xx:xx:xx.
  It is set in the DT (`local-bd-address`, little endian) on `&wcnss_bt`.
- Tested: the controller powers up with that address, and a scan finds nearby devices. Pairing and audio
  are not tested yet.
- Use `bluetoothctl` (`power on`, `scan on`, `pair <addr>`).

## Wi-Fi (works, 2.4 GHz)
- Pronto (WCNSS) core plus WCN3620 radio (`qcom,wcn3620` in the DT), driver `wcn36xx`.
- Firmware in `/lib/firmware/qcom/msm8953/samsung/a11q/`: `wcnss.mdt`/`.bNN` from NON-HLOS
  (`firmware/ex/NON-HLOS.bin`, `image/`), and `WCNSS_qcom_wlan_nv.bin` from the vendor partition.
- The driver would report an all-zero MAC, so the interface couldn't come up. The factory MAC
  xx:xx:xx:xx:xx:xx (`wifi/.mac.info` in **sec_efs**, Samsung's /efs) is set in the DT
  (`local-mac-address` on `&wcnss_wifi`), so wcn36xx starts with it. iwd's `DefaultInterface=wcn36xx`
  quirk keeps that interface instead of making its own.
- Earlier the MAC came from a udev `.link` file with xx:xx:xx:xx:xx:xx (from the modem's `efs` partition,
  a Qualcomm placeholder). That raced iwd at boot: sometimes iwd tried to bring wlan0 up before the MAC
  was set and gave up. The DT address fixes that. The old file is in `/root/old-config/` on the phone.
  The router now sees a new MAC, and the DHCP address can change between boots.
- Since Phosh: NetworkManager drives iwd (`wifi.backend=iwd`) and does DHCP; iwd's own network
  configuration is off (`/etc/iwd/main.conf`, the old file is `main.conf.pre-nm` on the phone). NM picked
  up iwd's saved networks by itself. DNS still goes through systemd-resolved. NM leaves `usb0` alone
  (`unmanaged-devices`), systemd-networkd keeps it.
- Kernel needs AF_ALG (`CRYPTO_USER_API_HASH`/`SKCIPHER`) for iwd, and Landlock for pacman 7's sandbox.
- Join a network: Phosh's Wi-Fi menu, or `nmcli --ask device wifi connect "<SSID>"` (asks for the passphrase).

## USB
- **Device mode** (to a computer): NCM network gadget, phone 172.16.42.1.
- **Host mode** works: plug in a hub and the Type-C driver switches the port to host and powers it.
  Tested with a hub, a Realtek r8152 Ethernet adapter and a card reader. The phone cannot charge
  through a hub while hosting: the PMI632 has no USB PD, so no power role swap.
- **Link drops**: the PMI632 Type-C block only notices a partner when VBUS changes, so the Type-C driver
  (`qcom_pmic_tcpm`) can miss a computer already attached at boot, and the link can drop on a role
  change. `try-power-role = "sink"` in the DT helps; `a11-usb-watch` (in `rootfs-overlay/`) catches the
  rest: if the link stays down about 10 s, it cycles the controller role (host, then device), which
  brings it back. Its log: `journalctl -u a11-usb-watch`.

## Reaching the phone
- USB: `ssh root@172.16.42.1`. The phone hands out DHCP in 172.16.42.0/24; on mpc the address was set
  by hand (`ip addr add 172.16.42.2/24 dev enx…`). The gadget MAC is random on each boot, so the
  `enx…` name on mpc changes every boot.
- Wi-Fi: the address NetworkManager gets from your network.
- Log in as root with the Mac/mpc SSH keys or the root password (change the default `toor`).
- Download mode: `reboot download` over SSH, or the buttons: hold Power + Volume Down ~10 s to power
  off, then hold Volume Up + Volume Down while plugging in USB, and press Volume Up at the warning.

## Desktop: Phosh (works)
- Phosh 0.59 (Arch Linux ARM `extra`): `phosh phoc squeekboard phosh-mobile-settings feedbackd networkmanager
  xdg-desktop-portal-phosh gnome-console`, 375 packages with dependencies. The root filesystem went from 2.0 to 4.2 GB used (the
  downloaded packages in `/var/cache/pacman/pkg` included).
- Arch ships no unit for it, so `/etc/systemd/system/phosh.service` is upstream's: it logs in user 1000
  (`alarm`) on tty7 and starts `phosh-session`; `graphical.target` is the default. It switches to tty7 first
  (`ExecStartPre=chvt 7`): logind only activates the session while its VT is in front, and phoc otherwise
  gives up after 10 s ("Timeout waiting session to become active").
- **Unlocking**: the lock screen takes the `alarm` user's password, which is locked in the Arch Linux ARM
  image. Set one (digits only works as a PIN on Phosh's keypad): `passwd alarm`.
- Scale 2 (`/etc/phosh/phoc.ini`, `[output:DSI-1]`): 720x1560 on a 68x148 mm panel gives a 360x780 layout.
- Suspend is masked (`sleep.target` and friends) and dconf defaults (`/etc/dconf/db/local.d/00-a11`) turn
  off suspend on idle, because suspend/resume isn't tested on this kernel. The same file turns the
  on-screen keyboard on.
- Screenshots over SSH: `su alarm -c "XDG_RUNTIME_DIR=/run/user/1000 WAYLAND_DISPLAY=wayland-0 grim x.png"`.
- **Memory** (`a11-measure`, `a11-memdetail` in `rootfs-overlay/`; RAM used, idle on the lock screen, 60 s):

  | Setup | RAM used | CPU (all cores) |
  |---|---|---|
  | Console only (NetworkManager running) | 308 MB | 0.1% |
  | Phosh as installed | 1039 MB | 1.0% |
  | Unneeded session services off | 824 MB | 0.2% |
  | Plus `MALLOC_ARENA_MAX=2` | 616 MB | 0.2% |
  | After a cold boot (all of the above) | 563 MB | 0.2% |

  So Phosh costs about 255 MB. The biggest single fix is `MALLOC_ARENA_MAX=2` (`/etc/environment.d/` for
  the systemd user services, `Environment=` in `phosh.service` for phoc, which runs outside the user
  manager): with 8 cores glibc gave most threads their own heap, and squeekboard alone went from 62 to 22 MB.
- Turned off (`a11-phosh-trim`, as `systemctl --global mask`): the GNOME settings daemons for Color,
  Datetime, Housekeeping, PrintNotifications, Sharing, Smartcard and UsbProtection, ibus (squeekboard is
  the input method), and the gvfs udisks monitor (which also keeps udisksd from starting, so SD cards
  aren't mounted automatically). Hidden autostart entries in `~alarm/.config/autostart`: geoclue demo
  agent, localsearch, Evolution alarms. The session file still lists the masked daemons, but only through
  `Wants=`, so the session starts without them. WirePlumber's camera monitors are off too.
- stevia (Phosh's other keyboard) was tried: 40 MB against squeekboard's 22 MB, so squeekboard stays.
- Left: phoc dirties about 20 MB of `libLLVM` just by loading Mesa (freedreno doesn't use LLVM; a Mesa
  built without it would save that in every GL program). phosh and phoc are about 100 MB each.
- **Sound from apps doesn't work yet.** PipeWire (pulled in by Phosh) has no UCM profile for the card; with
  the `pro-audio` profile and 2-channel S16 forced (`51-a11-audio.conf`) the sink opens `hw:0,0` but the
  stream stays PREPARED and never starts, also with mmap off. `aplay -D hw:0,0` still works (when
  PipeWire isn't holding the device).
- Screen wake: the panel doesn't answer the DCS brightness read, so `actual_brightness` used to fail and
  Phosh brought the screen back from idle blanking at 160 of 4095 (it looked black). The panel driver no
  longer reads the level back (`drm/panel: boe-ft8165: drop the DCS brightness read-back`); blank and
  unblank now keep the level. Checked on the phone (2026-12-10): the lock screen shows, and the power key
  and a double tap turn the screen back on at full brightness.
- systemd-backlight saves the level at shutdown and restores it at boot. After one session it had saved 160
  (set by the brightness slider or by Phosh, not found yet); it stayed at 4095 while it was
  logged through the double-tap tests.
- Browser: GNOME Web (`epiphany`, 3 packages: WebKitGTK was already installed for Phosh). With archlinux.org
  open it takes about 530 MB PSS (the app about 200 MB, two web processes about 125 MB each, the network
  process 75 MB), measured with `MALLOC_ARENA_MAX=2` as the session sets it.
- Later Epiphany stopped drawing pages: the address bar shows the URL, the network process fetches it,
  the page processes sit idle, but the view stays blank and the UI process spins at 70-90% CPU. Not the
  network (curl and libsoup work), not DMA-BUF, compositing or GSK (all turned off), not ad-block (293 MB
  of compiled filters in ~/.cache/epiphany/adblock, but off made no difference), not the theme's GTK4 CSS.
  Unsolved.
- Firefox 161 (`firefox`, 285 MB) renders pages: about 590-690 MB PSS with two or three tabs. Desktop
  Firefox won't get narrower than about 450 points and postmarketOS's mobile-config-firefox isn't packaged
  for Arch Linux ARM, so the overlay does the same job its way:
  - `/usr/lib/firefox/defaults/pref/a11-autoconfig.js` makes Firefox run `/usr/lib/firefox/a11-mobile.cfg`
    at start (Firefox's "autoconfig").
  - `a11-mobile.cfg` sets defaults (still changeable in about:config): an Android user agent (version taken
    from Firefox itself) so sites send phone layouts, `<meta viewport>`, touch events, pinch and double tap
    zoom, touch density, no first-run pages, no preloaded spare process, tabs unloaded when memory is low.
  - It registers `/usr/lib/firefox/a11-mobile/userChrome.css` for Firefox's own window only: no minimum
    width, and no title bar buttons, Forward, Home, sidebar, account, extensions, bookmark star and the like.
    Left: tabs, +, the tab list, Back, Reload, the address bar and the menu.
  - Pacman leaves these files alone on Firefox updates (it doesn't own them).
  - Firefox takes Web's place in Phosh's app grid: `/usr/local/share/applications/firefox.desktop` is the
    packaged launcher plus `X-Purism-FormFactor=Workstation;Mobile;` (Phosh shows only apps marked
    phone-friendly until "Show All Apps"), and `org.gnome.Epiphany.desktop` there hides Web
    (`NoDisplay=true`). /usr/local/share comes before /usr/share, so these win and survive updates.
  Swipe Back works in Firefox (Alt+Left). Site isolation (Fission) is left on: turning it off would save
  memory but weakens the separation between sites.
- Not tested yet: unlocking (needs `passwd alarm` first), touch inside the session, and the on-screen keyboard.

## Gestures
- Swipe in from the left or right edge = **Back**, like Android. `a11-gestures` (Python, about 21 MB) puts a
  16-point invisible strip on each side edge (wlr-layer-shell, "top" layer, so the lock screen covers it, and
  exclusive zone 0, so it stays clear of the top bar, home bar and keyboard). A swipe that starts there and
  travels 56 points inward presses the Back key of the app in front: `alt+Left` by default (Epiphany, GNOME
  apps), set per app in `/etc/a11-gestures.conf` or `~/.config/a11-gestures.conf`. It buzzes when far enough.
- The app in front comes from wlr-foreign-toplevel-management; keys are sent with `wtype` (virtual keyboard
  protocol). Nothing happens when no app has focus (lock screen, home).
- Runs as the user unit `a11-gestures.service` (enabled with `systemctl --global enable`).
  `a11-gestures --debug` prints touches and actions; `journalctl --user -u a11-gestures` shows each Back.
- Needs `wtype python-pywayland`. The Python bindings for the two wlr protocols are in
  `/usr/local/lib/a11-gestures/protocols/`, made with `pywayland-scanner` (needs `pkgconf wlr-protocols
  wayland-protocols`) and edited to import the core protocols from pywayland.
- Trade-off: a tap on the outer 16 points of the app area goes to the strip, not the app.
- **Double tap an empty spot** on the lock screen, or on the home screen with no app open, to turn the
  screen off (it locks first if unlocked, like the power key; double tap to wake still works after).
  Taps on Phosh's own surfaces never reach other Wayland clients, so `doubletap.py` reads the touchscreen's
  evdev node; `/etc/udev/rules.d/70-a11-touchscreen-uaccess.rules` lets the user at the screen read the
  touchscreen only (not the buttons). What is under the finger comes from Phosh's accessibility tree
  (AT-SPI): only a spot with no button, key, entry or other control counts as empty, so the PIN keypad,
  app icons and search are safe. The top bar is excluded (one tap there opens quick settings).
  Locked state: logind's `LockedHint` (Phosh's `org.gnome.ScreenSaver.GetActive` means blanked, not locked).
  Screen off: `PowerSaveMode=3` on `org.gnome.Mutter.DisplayConfig`. Settings: `[DoubleTap]` in the conf.
  The helper is about 32 MB with this on (21 MB without).

## Themes
- Swappable themes for Phosh, its lock screen, the keyboard and GTK4 apps: `a11-theme list`,
  `a11-theme apply <id>`, or the **Themes** app in the app grid. Each theme is a folder in
  `/usr/share/a11-themes/` (or `~/.local/share/a11-themes/`) with a `theme.ini` (palette, fonts, radius,
  wallpaper) and artwork; nothing about a theme is in the code. Format: `/usr/share/a11-themes/README.md`.
- Included: `phosh` (stock), `bunny-pop` (light: sky blue, bubblegum pink, cream; Nunito) and
  `denim-night` (dark: denim navy, baby blue, pink). Inspired by NewJeans' look, with original artwork
  (no logos, photos or the group's mascot). Font: `ttf-nunito`.
- How: Phosh and squeekboard are GTK3 and name their colours (`@define-color phosh_bg_color` ...); the
  user stylesheet `~/.config/gtk-3.0/gtk.css` has the highest priority, so redefining those names and a
  few rules restyles them. libadwaita apps take CSS variables from `~/.config/gtk-4.0/gtk.css`.
- GTK3 reads those files only at start, so applying restarts `phosh.service` (back on the lock screen in
  about 30 s). Killing only the shell (`mobi.phosh.Shell.service`) ends the whole session instead.
  `/etc/polkit-1/rules.d/50-a11-theme.rules` lets an active local wheel user restart `phosh.service`
  without a password, so the Themes app can apply a theme.
- Not done: blur (Phosh's compositor can't), icon themes, sounds.

## Not working yet
Sound through PipeWire (so in Phosh apps), voice calls, video decode (venus firmware not installed), sensors,
cameras, the LCD bias regulator, and a proper kernel fix for Type-C attach detection.
