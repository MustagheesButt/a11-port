// SPDX-License-Identifier: GPL-2.0-only
/*
 * FocalTech FT8615 in-cell touch controller on SPI (FT8719 boot ROM family).
 *
 * The controller has no flash: its firmware is uploaded to RAM after every
 * reset. The bus protocol, upload sequence and report format were recovered
 * from the Samsung Galaxy A11 (SM-A115F) stock kernel.
 *
 * The controller is part of the display driver IC and goes down with the panel
 * (supplies and reset). With a "panel" phandle in the DT the driver follows the
 * panel: it loads the firmware when the panel is enabled. When the panel is
 * being disabled it puts the firmware into gesture mode (wake_gesture, the
 * panel must then stay powered while off) or stops.
 *
 * Gesture mode, as in the stock driver: registers 0xd1, 0xd2, 0xd5-0xd8 = 0xff
 * (gesture masks), then 0xd0 = 1. The firmware raises the IRQ for a gesture;
 * the touch frame is read as usual, then register 0xd3 holds the gesture id
 * (0x24 double tap) and the point count. A double tap sends KEY_POWER on its
 * own input device, which turns the screen back on.
 *
 * Bus protocol (SPI mode 1). Every transfer sends byte 0 on its own, waits
 * 30 us, then clocks the rest full duplex.
 *   status:  tx 05 00, rx[1] = status. Idle when (status & 0x81) is 0 in the
 *            boot ROM, 1 once the firmware runs.
 *   command: tx c0, n | (read ? 0xa0 : 0), cmd..., [datalen_hi, datalen_lo
 *            once the firmware runs]; n counts the bytes after the second.
 *   data:    tx 3f, data... (write) or 3f + n+2 dummy bytes (read; the reply is
 *            n data bytes and a little-endian CRC-16/0x8408 over them).
 *            A read without a command is just the data phase: that is how the
 *            touch frame is fetched.
 */

#include <linux/delay.h>
#include <linux/firmware.h>
#include <linux/gpio/consumer.h>
#include <linux/input.h>
#include <linux/input/mt.h>
#include <linux/input/touchscreen.h>
#include <linux/interrupt.h>
#include <linux/module.h>
#include <linux/mod_devicetable.h>
#include <linux/mutex.h>
#include <linux/of.h>
#include <linux/slab.h>
#include <linux/spi/spi.h>
#include <linux/workqueue.h>

#include <drm/drm_panel.h>

#define FTS_DEFAULT_FW		"focaltech/ft8615_hlt_boe.bin"

#define FTS_BOOT_ID		0x8719
#define FTS_PRAM_MAX		0x10000
#define FTS_PKT_LEN		4092
#define FTS_BUF_LEN		(FTS_PKT_LEN + 16)

#define FTS_CMD_STATUS		0x05
#define FTS_CMD_HDR		0xc0
#define FTS_CMD_DATA		0x3f
#define FTS_BOOT_START		0x55
#define FTS_BOOT_READ_ID	0x90
#define FTS_BOOT_WRITE		0xae
#define FTS_BOOT_ECC_CALC	0xcc
#define FTS_BOOT_ECC_READ	0xcd
#define FTS_BOOT_ECC_DONE	0xce
#define FTS_BOOT_START_APP	0x08
#define FTS_REG_CHIP_ID		0xa3
#define FTS_REG_FW_VER		0xa6
#define FTS_REG_GESTURE_EN	0xd0
#define FTS_REG_GESTURE_OUT	0xd3
#define FTS_GESTURE_DOUBLE_TAP	0x24

/* Gesture enable masks, all set as in the stock driver. */
static const u8 fts_gesture_regs[] = { 0xd1, 0xd2, 0xd5, 0xd6, 0xd7, 0xd8 };

static bool wake_gesture = true;
module_param(wake_gesture, bool, 0644);
MODULE_PARM_DESC(wake_gesture, "Double tap on the dark screen sends KEY_POWER");

#define FTS_MAX_POINTS		10
/*
 * Touch frame, fetched with a bare data-phase read (no command): gesture id,
 * point count (0xff: none), 6 bytes per point, then data this driver ignores.
 */
#define FTS_REPORT_LEN		90

struct fts_data {
	struct spi_device *spi;
	struct input_dev *input;
	struct input_dev *keys;		/* KEY_POWER from the wake gesture */
	struct gpio_desc *reset;
	struct touchscreen_properties prop;
	struct drm_panel_follower follower;
	struct work_struct start_work;	/* (re)load the firmware, then enable the IRQ */
	struct mutex lock;		/* bus access */
	const u8 *fw;
	size_t fw_len;
	bool app;			/* firmware running (not boot ROM) */
	bool irq_on;
	bool gesture;			/* in gesture mode: the panel is off */
	unsigned long wake_sent;	/* jiffies of the last KEY_POWER */
	u8 *tx;
	u8 *rx;
};

static u16 fts_crc16(const u8 *buf, size_t len)
{
	u16 crc = 0xffff;
	int b;

	while (len--) {
		crc ^= *buf++;
		for (b = 0; b < 8; b++)
			crc = crc & 1 ? (crc >> 1) ^ 0x8408 : crc >> 1;
	}
	return crc;
}

/* The checksum the boot ROM computes over RAM: 16-bit big-endian words, init 0. */
static u16 fts_ecc(const u8 *buf, size_t len)
{
	u16 ecc = 0;
	size_t i;
	int b;

	for (i = 0; i + 1 < len; i += 2) {
		ecc ^= buf[i] << 8 | buf[i + 1];
		for (b = 0; b < 16; b++)
			ecc = ecc & 1 ? (ecc >> 1) ^ 0x8408 : ecc >> 1;
	}
	return ecc;
}

/* One bus transfer of ts->tx (len bytes); the reply lands in ts->rx. */
static int fts_spi(struct fts_data *ts, unsigned int len)
{
	struct spi_transfer xfer[2] = {
		{
			.tx_buf = ts->tx,
			.rx_buf = ts->rx,
			.len = 1,
			.delay = { .value = 30, .unit = SPI_DELAY_UNIT_USECS },
		},
		{
			.tx_buf = ts->tx + 1,
			.rx_buf = ts->rx + 1,
			.len = len - 1,
		},
	};
	int ret;

	ret = spi_sync_transfer(ts->spi, xfer, len > 1 ? 2 : 1);
	usleep_range(150, 200);
	return ret;
}

static int fts_wait_idle(struct fts_data *ts)
{
	u8 want = ts->app ? 1 : 0;
	int i, ret;

	for (i = 0; i < 100; i++) {
		ts->tx[0] = FTS_CMD_STATUS;
		ts->tx[1] = 0;
		ret = fts_spi(ts, 2);
		if (ret)
			return ret;
		if ((ts->rx[1] & 0x81) == want)
			return 0;
	}
	return -ETIMEDOUT;
}

static int fts_cmd(struct fts_data *ts, const u8 *cmd, unsigned int cmdlen,
		   bool read, unsigned int datalen)
{
	unsigned int n = cmdlen + (ts->app ? 2 : 0);
	int ret;

	if (!cmdlen || n > 12)
		return -EINVAL;

	/* The stock driver ignores a busy controller here, and so do we. */
	fts_wait_idle(ts);

	ts->tx[0] = FTS_CMD_HDR;
	ts->tx[1] = read ? 0xa0 | n : n;
	memcpy(ts->tx + 2, cmd, cmdlen);
	if (ts->app) {
		ts->tx[2 + cmdlen] = datalen >> 8;
		ts->tx[3 + cmdlen] = datalen;
	}
	ret = fts_spi(ts, n + 2);
	if (ret)
		return ret;
	return fts_wait_idle(ts);
}

static int fts_write(struct fts_data *ts, const u8 *cmd, unsigned int cmdlen,
		     const u8 *data, unsigned int len)
{
	int ret;

	if (len > FTS_PKT_LEN)
		return -EINVAL;
	ret = fts_cmd(ts, cmd, cmdlen, false, len);
	if (ret || !len)
		return ret;
	ts->tx[0] = FTS_CMD_DATA;
	memcpy(ts->tx + 1, data, len);
	return fts_spi(ts, len + 1);
}

static int fts_read(struct fts_data *ts, const u8 *cmd, unsigned int cmdlen,
		    u8 *data, unsigned int len)
{
	u16 crc;
	int ret;

	if (len + 3 > FTS_BUF_LEN)
		return -EINVAL;
	if (cmdlen) {
		ret = fts_cmd(ts, cmd, cmdlen, true, len);
		if (ret)
			return ret;
	}
	memset(ts->tx, 0, len + 3);
	ts->tx[0] = FTS_CMD_DATA;
	ret = fts_spi(ts, len + 3);
	if (ret)
		return ret;
	crc = ts->rx[1 + len] | ts->rx[2 + len] << 8;
	if (crc != fts_crc16(ts->rx + 1, len))
		return -EIO;
	memcpy(data, ts->rx + 1, len);
	return 0;
}

static int fts_read_reg(struct fts_data *ts, u8 reg, u8 *val)
{
	return fts_read(ts, &reg, 1, val, 1);
}

static int fts_write_reg(struct fts_data *ts, u8 reg, u8 val)
{
	return fts_write(ts, &reg, 1, &val, 1);
}

static int fts_enter_boot(struct fts_data *ts)
{
	u8 cmd, id[2] = { 0 };
	int i, j;

	ts->app = false;
	for (i = 0; i < 30; i++) {
		gpiod_set_value_cansleep(ts->reset, 1);
		usleep_range(1000, 2000);
		gpiod_set_value_cansleep(ts->reset, 0);
		msleep(8);

		for (j = 0; j < 3; j++) {
			cmd = FTS_BOOT_START;
			if (fts_write(ts, &cmd, 1, NULL, 0))
				continue;
			msleep(8);
			cmd = FTS_BOOT_READ_ID;
			if (fts_read(ts, &cmd, 1, id, 2))
				continue;
			if ((id[0] << 8 | id[1]) == FTS_BOOT_ID)
				return 0;
		}
	}
	dev_err(&ts->spi->dev, "boot ROM not answering (last id %02x%02x)\n",
		id[0], id[1]);
	return -ENODEV;
}

static int fts_ecc_tp(struct fts_data *ts, u32 addr, u32 len, u16 *ecc)
{
	u8 cmd[7] = {
		FTS_BOOT_ECC_CALC, addr >> 16, addr >> 8, addr,
		len >> 16, len >> 8, len,
	};
	u8 val[2];
	int i, ret;

	ret = fts_write(ts, cmd, sizeof(cmd), NULL, 0);
	if (ret)
		return ret;
	msleep(2);

	for (i = 0; i < 100; i++) {
		cmd[0] = FTS_BOOT_ECC_DONE;
		ret = fts_read(ts, cmd, 1, val, 1);
		if (!ret && val[0] == 0)
			break;
		usleep_range(1000, 1500);
	}

	cmd[0] = FTS_BOOT_ECC_READ;
	ret = fts_read(ts, cmd, 1, val, 2);
	if (ret)
		return ret;
	*ecc = val[0] << 8 | val[1];
	return 0;
}

/* Reset the controller, upload the firmware to its RAM and start it. Lock held. */
static int fts_load_fw(struct fts_data *ts)
{
	struct device *dev = &ts->spi->dev;
	u8 cmd[6], ver = 0;
	u16 ecc;
	u32 off, n;
	int ret;

	ret = fts_enter_boot(ts);
	if (ret)
		return ret;

	for (off = 0; off < ts->fw_len; off += n) {
		n = min_t(u32, FTS_PKT_LEN, ts->fw_len - off);
		cmd[0] = FTS_BOOT_WRITE;
		cmd[1] = off >> 16;
		cmd[2] = off >> 8;
		cmd[3] = off;
		cmd[4] = n >> 8;
		cmd[5] = n;
		ret = fts_write(ts, cmd, 6, ts->fw + off, n);
		if (ret) {
			dev_err(dev, "firmware write at 0x%x failed: %d\n", off, ret);
			return ret;
		}
		usleep_range(3000, 3500);
	}

	ret = fts_ecc_tp(ts, 0, ts->fw_len, &ecc);
	if (ret)
		return ret;
	if (ecc != fts_ecc(ts->fw, ts->fw_len)) {
		dev_err(dev, "firmware checksum mismatch: chip %04x, host %04x\n",
			ecc, fts_ecc(ts->fw, ts->fw_len));
		return -EIO;
	}

	/*
	 * Start the firmware. The status poll that follows the command already
	 * sees the firmware (app-mode idle), so send it without the boot-mode wait.
	 */
	fts_wait_idle(ts);
	ts->tx[0] = FTS_CMD_HDR;
	ts->tx[1] = 1;
	ts->tx[2] = FTS_BOOT_START_APP;
	ret = fts_spi(ts, 3);
	if (ret)
		return ret;
	ts->app = true;
	ret = fts_wait_idle(ts);
	if (ret) {
		dev_err(dev, "firmware did not start\n");
		return ret;
	}

	fts_read_reg(ts, FTS_REG_FW_VER, &ver);
	dev_info(dev, "firmware loaded (%zu bytes), version 0x%02x\n", ts->fw_len, ver);
	return 0;
}

static void fts_irq_off(struct fts_data *ts)
{
	if (ts->irq_on) {
		disable_irq(ts->spi->irq);
		ts->irq_on = false;
	}
}

static void fts_start_work(struct work_struct *work)
{
	struct fts_data *ts = container_of(work, struct fts_data, start_work);
	int ret;

	fts_irq_off(ts);
	mutex_lock(&ts->lock);
	ts->gesture = false;
	ret = fts_load_fw(ts);
	mutex_unlock(&ts->lock);
	if (ret) {
		dev_err(&ts->spi->dev, "firmware load failed: %d\n", ret);
		return;
	}
	enable_irq(ts->spi->irq);
	ts->irq_on = true;
}

/* Stop: the panel (and the controller with it) is about to lose power. */
static void fts_stop(struct fts_data *ts)
{
	cancel_work_sync(&ts->start_work);
	fts_irq_off(ts);
	mutex_lock(&ts->lock);
	ts->app = false;
	mutex_unlock(&ts->lock);

	/* Release any contacts still down. */
	input_mt_sync_frame(ts->input);
	input_sync(ts->input);
}

/*
 * Gesture mode, as the stock driver enters it before the panel goes dark: the
 * firmware keeps scanning at a low rate and raises the IRQ for a gesture.
 */
static int fts_enter_gesture(struct fts_data *ts)
{
	unsigned int i, r;
	u8 val = 0;
	int ret = -EIO;

	mutex_lock(&ts->lock);
	for (i = 0; i < 5 && ts->app; i++) {
		for (r = 0; r < ARRAY_SIZE(fts_gesture_regs); r++)
			fts_write_reg(ts, fts_gesture_regs[r], 0xff);
		fts_write_reg(ts, FTS_REG_GESTURE_EN, 1);
		usleep_range(1000, 2000);
		ret = fts_read_reg(ts, FTS_REG_GESTURE_EN, &val);
		if (!ret && val == 1)
			break;
	}
	if (!ret && val != 1)
		ret = -EIO;
	ts->gesture = !ret;
	mutex_unlock(&ts->lock);
	return ret;
}

static int fts_panel_enabled(struct drm_panel_follower *follower)
{
	struct fts_data *ts = container_of(follower, struct fts_data, follower);

	schedule_work(&ts->start_work);
	return 0;
}

static int fts_panel_disabling(struct drm_panel_follower *follower)
{
	struct fts_data *ts = container_of(follower, struct fts_data, follower);
	int ret;

	if (wake_gesture) {
		cancel_work_sync(&ts->start_work);
		ret = fts_enter_gesture(ts);
		if (!ret) {
			dev_info(&ts->spi->dev, "gesture mode on\n");
			/* Release any contacts still down. */
			input_mt_sync_frame(ts->input);
			input_sync(ts->input);
			return 0;
		}
		dev_warn(&ts->spi->dev, "gesture mode failed: %d\n", ret);
	}
	fts_stop(ts);
	return 0;
}

static const struct drm_panel_follower_funcs fts_follower_funcs = {
	.panel_enabled = fts_panel_enabled,
	.panel_disabling = fts_panel_disabling,
};

static void fts_gesture_irq(struct fts_data *ts)
{
	u8 cmd = FTS_REG_GESTURE_OUT, d[FTS_REPORT_LEN], g[8];
	int ret1, ret2;

	mutex_lock(&ts->lock);
	/* The stock driver reads the frame first, then the gesture. */
	ret1 = fts_read(ts, NULL, 0, d, sizeof(d));
	ret2 = fts_read(ts, &cmd, 1, g, sizeof(g));
	mutex_unlock(&ts->lock);
	dev_dbg(&ts->spi->dev, "gesture irq: frame %d %*ph | d3 %d %*ph\n",
		ret1, 8, d, ret2, 8, g);

	/* 0x24 at the press; the release reads 0. */
	if (ret2 || g[0] != FTS_GESTURE_DOUBLE_TAP)
		return;
	/* One press per wake: a second one would turn the screen off again. */
	if (time_before(jiffies, ts->wake_sent + 2 * HZ))
		return;
	ts->wake_sent = jiffies;
	input_report_key(ts->keys, KEY_POWER, 1);
	input_sync(ts->keys);
	input_report_key(ts->keys, KEY_POWER, 0);
	input_sync(ts->keys);
}

static irqreturn_t fts_irq(int irq, void *dev_id)
{
	struct fts_data *ts = dev_id;
	struct input_dev *input = ts->input;
	u8 d[FTS_REPORT_LEN];
	int i, ret;

	if (ts->gesture) {
		fts_gesture_irq(ts);
		return IRQ_HANDLED;
	}

	mutex_lock(&ts->lock);
	ret = ts->app ? fts_read(ts, NULL, 0, d, sizeof(d)) : -EAGAIN;
	mutex_unlock(&ts->lock);
	if (ret) {
		dev_warn_ratelimited(&ts->spi->dev, "touch read failed: %d\n", ret);
		return IRQ_HANDLED;
	}

	/* The firmware reports 0xef bytes when it has crashed. */
	if (d[1] == 0xef && d[2] == 0xef && d[3] == 0xef) {
		dev_warn(&ts->spi->dev, "firmware crashed, reloading\n");
		schedule_work(&ts->start_work);
		return IRQ_HANDLED;
	}

	for (i = 0; i < FTS_MAX_POINTS; i++) {
		const u8 *p = &d[2 + 6 * i];
		unsigned int id = p[2] >> 4, event = p[0] >> 6;
		unsigned int x = (p[0] & 0x0f) << 8 | p[1];
		unsigned int y = (p[2] & 0x0f) << 8 | p[3];
		bool down = event == 0 || event == 2;	/* 0 down, 1 up, 2 contact */

		if (id >= FTS_MAX_POINTS)
			break;
		input_mt_slot(input, id);
		input_mt_report_slot_state(input, MT_TOOL_FINGER, down);
		if (down)
			touchscreen_report_pos(input, &ts->prop, x, y, true);
	}
	input_mt_sync_frame(input);
	input_sync(input);
	return IRQ_HANDLED;
}

static void fts_cancel_work(void *data)
{
	struct fts_data *ts = data;

	cancel_work_sync(&ts->start_work);
}

static int fts_probe(struct spi_device *spi)
{
	struct device *dev = &spi->dev;
	const struct firmware *fw;
	const char *fw_name = FTS_DEFAULT_FW;
	struct fts_data *ts;
	u32 code_len;
	int ret;

	ts = devm_kzalloc(dev, sizeof(*ts), GFP_KERNEL);
	if (!ts)
		return -ENOMEM;
	ts->spi = spi;
	mutex_init(&ts->lock);
	INIT_WORK(&ts->start_work, fts_start_work);
	spi_set_drvdata(spi, ts);

	spi->mode = SPI_MODE_1;
	spi->bits_per_word = 8;
	ret = spi_setup(spi);
	if (ret)
		return ret;

	/* Wait for the panel before registering anything, so a deferral is cheap. */
	if (drm_is_panel_follower(dev)) {
		struct device_node *np = of_parse_phandle(dev->of_node, "panel", 0);
		struct drm_panel *panel = of_drm_find_panel(np);

		of_node_put(np);
		if (IS_ERR(panel))
			return dev_err_probe(dev, PTR_ERR(panel), "panel not ready\n");
	}

	ts->tx = devm_kzalloc(dev, FTS_BUF_LEN, GFP_KERNEL);
	ts->rx = devm_kzalloc(dev, FTS_BUF_LEN, GFP_KERNEL);
	if (!ts->tx || !ts->rx)
		return -ENOMEM;

	ts->reset = devm_gpiod_get(dev, "reset", GPIOD_OUT_LOW);
	if (IS_ERR(ts->reset))
		return dev_err_probe(dev, PTR_ERR(ts->reset), "no reset gpio\n");

	of_property_read_string(dev->of_node, "firmware-name", &fw_name);
	ret = request_firmware(&fw, fw_name, dev);
	if (ret)
		return dev_err_probe(dev, ret, "cannot load %s\n", fw_name);

	/* Header at 0x100: RAM code length and its complement, big endian. */
	ret = -EINVAL;
	if (fw->size < 0x104)
		goto bad_fw;
	code_len = fw->data[0x100] << 8 | fw->data[0x101];
	if ((code_len ^ (fw->data[0x102] << 8 | fw->data[0x103])) != 0xffff ||
	    code_len < 0x120 || code_len > FTS_PRAM_MAX || code_len > fw->size)
		goto bad_fw;
	ts->fw = devm_kmemdup(dev, fw->data, code_len, GFP_KERNEL);
	ts->fw_len = code_len;
	release_firmware(fw);
	if (!ts->fw)
		return -ENOMEM;

	ts->input = devm_input_allocate_device(dev);
	if (!ts->input)
		return -ENOMEM;
	ts->input->name = "FocalTech FT8615 Touchscreen";
	ts->input->id.bustype = BUS_SPI;
	input_set_abs_params(ts->input, ABS_MT_POSITION_X, 0, 719, 0, 0);
	input_set_abs_params(ts->input, ABS_MT_POSITION_Y, 0, 1559, 0, 0);
	touchscreen_parse_properties(ts->input, true, &ts->prop);
	ret = input_mt_init_slots(ts->input, FTS_MAX_POINTS,
				  INPUT_MT_DIRECT | INPUT_MT_DROP_UNUSED);
	if (ret)
		return ret;
	ret = input_register_device(ts->input);
	if (ret)
		return ret;

	/* A separate device, so the touchscreen stays a plain touchscreen. */
	ts->keys = devm_input_allocate_device(dev);
	if (!ts->keys)
		return -ENOMEM;
	ts->keys->name = "FocalTech FT8615 Gestures";
	ts->keys->id.bustype = BUS_SPI;
	input_set_capability(ts->keys, EV_KEY, KEY_POWER);
	ret = input_register_device(ts->keys);
	if (ret)
		return ret;

	/* Enabled once the firmware runs. */
	ret = devm_request_threaded_irq(dev, spi->irq, NULL, fts_irq,
					IRQF_ONESHOT | IRQF_NO_AUTOEN,
					"focaltech-ft8615", ts);
	if (ret)
		return ret;

	if (drm_is_panel_follower(dev)) {
		/* Calls fts_panel_enabled() right away if the panel is on. */
		ts->follower.funcs = &fts_follower_funcs;
		ret = devm_drm_panel_add_follower(dev, &ts->follower);
		if (ret)
			return ret;
	} else {
		schedule_work(&ts->start_work);
	}

	/* Runs first on removal, before the follower and IRQ are released. */
	return devm_add_action_or_reset(dev, fts_cancel_work, ts);

bad_fw:
	dev_err(dev, "%s: bad firmware header\n", fw_name);
	release_firmware(fw);
	return ret;
}

static const struct of_device_id fts_of_match[] = {
	{ .compatible = "focaltech,ft8615" },
	{ }
};
MODULE_DEVICE_TABLE(of, fts_of_match);

static const struct spi_device_id fts_spi_ids[] = {
	{ "ft8615" },
	{ }
};
MODULE_DEVICE_TABLE(spi, fts_spi_ids);

static struct spi_driver fts_driver = {
	.driver = {
		.name = "focaltech-ft8615",
		.of_match_table = fts_of_match,
	},
	.id_table = fts_spi_ids,
	.probe = fts_probe,
};
module_spi_driver(fts_driver);

MODULE_DESCRIPTION("FocalTech FT8615 SPI touchscreen driver");
MODULE_LICENSE("GPL");
MODULE_FIRMWARE(FTS_DEFAULT_FW);
