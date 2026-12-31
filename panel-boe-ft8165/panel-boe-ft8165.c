// SPDX-License-Identifier: GPL-2.0-only
// Panel of the Samsung Galaxy A11 (SM-A115F), BOE FT8165 720x1560 video mode
// Generated with linux-mdss-dsi-panel-driver-generator from vendor device tree:
//   Copyright (c) 2013, The Linux Foundation. All rights reserved.

#include <linux/backlight.h>
#include <linux/delay.h>
#include <linux/mod_devicetable.h>
#include <linux/of.h>
#include <linux/gpio/consumer.h>
#include <linux/module.h>
#include <linux/regulator/consumer.h>

#include <drm/drm_mipi_dsi.h>
#include <drm/drm_modes.h>
#include <drm/drm_panel.h>
#include <drm/drm_probe_helper.h>

struct boe_ft8165 {
	struct drm_panel panel;
	struct mipi_dsi_device *dsi;
	struct gpio_desc *reset_gpio;
	struct regulator_bulk_data supplies[2];
	bool powered;
};

static inline struct boe_ft8165 *to_boe_ft8165(struct drm_panel *panel)
{
	return container_of_const(panel, struct boe_ft8165, panel);
}

static void boe_ft8165_reset(struct boe_ft8165 *ctx)
{
	gpiod_set_value_cansleep(ctx->reset_gpio, 0);
	usleep_range(5000, 6000);
	gpiod_set_value_cansleep(ctx->reset_gpio, 1);
	usleep_range(1000, 2000);
	gpiod_set_value_cansleep(ctx->reset_gpio, 0);
	usleep_range(12000, 13000);
}

static int boe_ft8165_on(struct boe_ft8165 *ctx)
{
	struct mipi_dsi_multi_context dsi_ctx = { .dsi = ctx->dsi };

	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x00, 0x00);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xff, 0x87, 0x19, 0x01);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x00, 0x80);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xff, 0x87, 0x19);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x00, 0x90);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xff, 0xa0);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x00, 0xa1);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xb3,
					 0x02, 0xd0, 0x06, 0x18);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x00, 0xa5);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xb3, 0x40);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x00, 0xa6);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xb3, 0xf8);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x00, 0x85);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xa7, 0x03);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x00, 0xd0);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xc3, 0x46);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x00, 0xd3);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xc3, 0x30);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x00, 0xd4);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xc3, 0x46);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x00, 0xd7);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xc3, 0x30);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x00, 0xd8);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xc3, 0x46);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x00, 0xdb);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xc3, 0x30);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x00, 0xca);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xc0, 0x80);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x00, 0x80);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xc2,
					 0x83, 0x01, 0x01, 0x81, 0x82, 0x01,
					 0x01, 0x81, 0x82, 0x00, 0x01, 0x81,
					 0x81, 0x00, 0x01, 0x81);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x00, 0x90);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xc2,
					 0x80, 0x00, 0x01, 0x81, 0x01, 0x00,
					 0x01, 0x81, 0x02, 0x00, 0x01, 0x81,
					 0x03, 0x00, 0x01, 0x81);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x00, 0xa0);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xc2,
					 0x8a, 0x0a, 0x00, 0x01, 0x8c, 0x89,
					 0x0a, 0x00, 0x01, 0x8c, 0x88, 0x0a,
					 0x00, 0x01, 0x8c);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x00, 0xb0);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xc2,
					 0x87, 0x0a, 0x00, 0x01, 0x8c, 0x00,
					 0x00, 0x00, 0x01, 0x81, 0x00, 0x00,
					 0x00, 0x01, 0x81);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x00, 0xc0);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xc2,
					 0x00, 0x00, 0x00, 0x01, 0x81, 0x00,
					 0x00, 0x00, 0x01, 0x81, 0x00, 0x00,
					 0x00, 0x01, 0x81);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x00, 0xd0);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xc2,
					 0x00, 0x00, 0x00, 0x01, 0x81, 0x00,
					 0x00, 0x00, 0x01, 0x81, 0x00, 0x00,
					 0x00, 0x01, 0x81);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x00, 0xe0);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xc2,
					 0x33, 0x33, 0x33, 0x33, 0x33, 0x33,
					 0x00, 0x00, 0x12, 0x00, 0x0a, 0x50,
					 0x01, 0x81);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x00, 0xf0);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xc2,
					 0x80, 0x00, 0x50, 0x05, 0x11, 0x80,
					 0x00, 0x50, 0x05, 0x11, 0xff, 0xff,
					 0xff, 0x01);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x00, 0x80);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xcb,
					 0xfd, 0xfd, 0xfc, 0x01, 0xfd, 0x01,
					 0x01, 0xfd, 0xfe, 0x02, 0xfd, 0x01,
					 0xfd, 0xfd, 0x01, 0x01);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x00, 0x90);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xcb,
					 0xff, 0x00, 0x00, 0x00, 0xff, 0x00,
					 0x00, 0x00, 0xff, 0x00, 0x00, 0x00,
					 0x00, 0x00, 0x00, 0x00);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x00, 0xa0);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xcb,
					 0x00, 0x00, 0x00, 0x00);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x00, 0xb0);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xcb,
					 0x51, 0x55, 0xa5, 0x55);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x00, 0xe0);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xc3, 0x35);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x00, 0xe4);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xc3, 0x35);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x00, 0xe8);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xc3, 0x35);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x00, 0x80);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xcc,
					 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
					 0x00, 0x00, 0x26, 0x29, 0x24, 0x04,
					 0x04, 0x18, 0x17, 0x16);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x00, 0x90);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xcc,
					 0x07, 0x09, 0x01, 0x25, 0x25, 0x22,
					 0x24, 0x03);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x00, 0x80);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xcd,
					 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
					 0x00, 0x00, 0x26, 0x29, 0x24, 0x04,
					 0x04, 0x18, 0x17, 0x16);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x00, 0x90);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xcd,
					 0x06, 0x08, 0x01, 0x25, 0x25, 0x22,
					 0x24, 0x02);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x00, 0xa0);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xcc,
					 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
					 0x00, 0x00, 0x26, 0x29, 0x24, 0x04,
					 0x04, 0x18, 0x17, 0x16);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x00, 0xb0);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xcc,
					 0x08, 0x06, 0x01, 0x25, 0x25, 0x24,
					 0x23, 0x02);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x00, 0xa0);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xcd,
					 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
					 0x00, 0x00, 0x26, 0x29, 0x24, 0x04,
					 0x04, 0x18, 0x17, 0x16);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x00, 0xb0);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xcd,
					 0x09, 0x07, 0x01, 0x25, 0x25, 0x24,
					 0x23, 0x03);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x00, 0x80);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xc0,
					 0x00, 0xb0, 0x00, 0x50, 0x00, 0x10);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x00, 0xa0);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xc0,
					 0x01, 0x7d, 0x00, 0x2d, 0x00, 0x10);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x00, 0xb0);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xc0,
					 0x00, 0xb0, 0x01, 0xaf, 0x10);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x00, 0xc1);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xc0,
					 0x00, 0xfa, 0x00, 0xc5, 0x00, 0xa7,
					 0x01, 0x27);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x00, 0xd7);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xc0,
					 0x00, 0xa7, 0x00, 0x53, 0x00, 0x10);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x00, 0xa5);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xc1,
					 0x00, 0x37, 0x00, 0x02);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x00, 0x82);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xce,
					 0x01, 0x09, 0x00, 0x90, 0x00, 0x90,
					 0x00, 0x60, 0x00, 0x60, 0x0d, 0x0e,
					 0x09);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x00, 0x90);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xce,
					 0x00, 0x82, 0x0d, 0x5c, 0x00, 0x82,
					 0x80, 0x09);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x00, 0xa0);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xce, 0x00, 0x00, 0x00);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x00, 0xb0);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xce, 0x11, 0x00, 0x00);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x00, 0xd1);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xce,
					 0x00, 0x0a, 0x01, 0x01, 0x00, 0x41,
					 0x01);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x00, 0xe1);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xce,
					 0x08, 0x02, 0x15, 0x02, 0x15, 0x02,
					 0x15, 0x00, 0x1e, 0x00, 0x44);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x00, 0xf1);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xce,
					 0x0f, 0x07, 0x0a, 0x01, 0x43, 0x02,
					 0x10, 0x01, 0xce);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x00, 0xb0);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xcf,
					 0x00, 0x00, 0x48, 0x4c);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x00, 0xb5);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xcf,
					 0x03, 0x03, 0x18, 0x1c);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x00, 0xc0);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xcf,
					 0x05, 0x05, 0xdc, 0xe0);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x00, 0xc5);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xcf,
					 0x00, 0x00, 0x08, 0x0c);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x00, 0x90);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xc0,
					 0x00, 0xb0, 0x00, 0x50, 0x00, 0x10);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x00, 0x82);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xcf, 0x06);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x00, 0x84);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xcf, 0x06);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x00, 0x87);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xcf, 0x06);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x00, 0x89);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xcf, 0x06);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x00, 0x8a);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xcf, 0x07);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x00, 0x8b);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xcf, 0x00);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x00, 0x8c);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xcf, 0x06);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x00, 0x92);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xcf, 0x06);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x00, 0x94);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xcf, 0x06);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x00, 0x97);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xcf, 0x06);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x00, 0x99);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xcf, 0x06);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x00, 0x9a);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xcf, 0x07);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x00, 0x9b);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xcf, 0x00);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x00, 0x9c);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xcf, 0x06);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x00, 0xa0);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xcf, 0x24);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x00, 0xa2);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xcf, 0x06);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x00, 0xa4);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xcf, 0x06);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x00, 0xa7);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xcf, 0x06);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x00, 0xa9);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xcf, 0x06);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x00, 0x87);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xa4, 0x0f);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x00, 0x89);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xa4, 0x0f);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x00, 0x8d);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xa4, 0x0f);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x00, 0x8f);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xa4, 0x0f);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x00, 0x85);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xa7, 0x00);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x00, 0xe8);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xc0, 0x40);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x00, 0x85);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xc4, 0x1e);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x00, 0x00);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xe1,
					 0x00, 0x01, 0x05, 0x0c, 0x28, 0x19,
					 0x22, 0x29, 0x33, 0x92, 0x3b, 0x42,
					 0x48, 0x4d, 0xeb, 0x52, 0x5a, 0x62,
					 0x69, 0xb6, 0x70, 0x77, 0x7f, 0x88,
					 0xb9, 0x92, 0x98, 0x9e, 0xa6, 0x48,
					 0xae, 0xb9, 0xc7, 0xd1, 0xfd, 0xda,
					 0xeb, 0xf7, 0xff, 0x9b);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x00, 0x00);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xe2,
					 0x00, 0x01, 0x05, 0x0b, 0x2b, 0x16,
					 0x1d, 0x24, 0x2e, 0x62, 0x36, 0x3d,
					 0x43, 0x48, 0xeb, 0x4d, 0x55, 0x5d,
					 0x64, 0xb6, 0x6b, 0x71, 0x79, 0x82,
					 0xb9, 0x8c, 0x92, 0x98, 0xa0, 0x48,
					 0xa8, 0xb3, 0xc1, 0xcb, 0xfd, 0xd9,
					 0xeb, 0xf7, 0xff, 0xdb);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x00, 0x00);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xe3,
					 0x00, 0x01, 0x05, 0x0c, 0x28, 0x19,
					 0x22, 0x29, 0x33, 0x92, 0x3b, 0x42,
					 0x48, 0x4d, 0xeb, 0x52, 0x5a, 0x62,
					 0x69, 0xb6, 0x70, 0x77, 0x7f, 0x88,
					 0xb9, 0x92, 0x98, 0x9e, 0xa6, 0x48,
					 0xae, 0xb9, 0xc7, 0xd1, 0xfd, 0xda,
					 0xeb, 0xf7, 0xff, 0x9b);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x00, 0x00);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xe4,
					 0x00, 0x01, 0x05, 0x0b, 0x2b, 0x16,
					 0x1d, 0x24, 0x2e, 0x62, 0x36, 0x3d,
					 0x43, 0x48, 0xeb, 0x4d, 0x55, 0x5d,
					 0x64, 0xb6, 0x6b, 0x71, 0x79, 0x82,
					 0xb9, 0x8c, 0x92, 0x98, 0xa0, 0x48,
					 0xa8, 0xb3, 0xc1, 0xcb, 0xfd, 0xd9,
					 0xeb, 0xf7, 0xff, 0xdb);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x00, 0x00);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xe5,
					 0x00, 0x01, 0x05, 0x0c, 0x28, 0x19,
					 0x22, 0x29, 0x33, 0x92, 0x3b, 0x42,
					 0x48, 0x4d, 0xeb, 0x52, 0x5a, 0x62,
					 0x69, 0xb6, 0x70, 0x77, 0x7f, 0x88,
					 0xb9, 0x92, 0x98, 0x9e, 0xa6, 0x48,
					 0xae, 0xb9, 0xc7, 0xd1, 0xfd, 0xda,
					 0xeb, 0xf7, 0xff, 0x9b);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x00, 0x00);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xe6,
					 0x00, 0x01, 0x05, 0x0b, 0x2b, 0x16,
					 0x1d, 0x24, 0x2e, 0x62, 0x36, 0x3d,
					 0x43, 0x48, 0xeb, 0x4d, 0x55, 0x5d,
					 0x64, 0xb6, 0x6b, 0x71, 0x79, 0x82,
					 0xb9, 0x8c, 0x92, 0x98, 0xa0, 0x48,
					 0xa8, 0xb3, 0xc1, 0xcb, 0xfd, 0xd9,
					 0xeb, 0xf7, 0xff, 0xdb);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x00, 0x82);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xc5, 0x50, 0x50);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x00, 0x84);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xc5, 0x32, 0x32, 0x60);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x00, 0x87);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xc5, 0x60, 0x0c);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x00, 0x00);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xd8, 0x29, 0x29);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x00, 0xa3);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xc5, 0x19);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x00, 0xa9);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xc5, 0x23);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x00, 0x80);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xa4, 0x70);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x00, 0x80);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xc5, 0x86, 0x86);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x00, 0x80);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xa7, 0x03);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x00, 0x8c);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xc3, 0x03, 0x00, 0x30);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x00, 0xb0);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xf5, 0x00);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x00, 0x82);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xa4, 0x29, 0x23);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x00, 0x89);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xc0, 0x03, 0x2a, 0x05);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x00, 0xb0);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xf3, 0x15, 0xea);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x00, 0xcb);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xc0, 0x19);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x00, 0xb0);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xca, 0x01);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x00, 0xb2);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xca, 0x0c);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x00, 0xb5);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xca, 0x04);
	mipi_dsi_dcs_write_seq_multi(&dsi_ctx, 0x00, 0x00);
	mipi_dsi_dcs_write_seq_multi(&dsi_ctx, 0xff, 0x00, 0x00, 0x00);
	mipi_dsi_dcs_write_seq_multi(&dsi_ctx, 0x00, 0x80);
	mipi_dsi_dcs_write_seq_multi(&dsi_ctx, 0xff, 0x00, 0x00);
	mipi_dsi_dcs_exit_sleep_mode_multi(&dsi_ctx);
	mipi_dsi_msleep(&dsi_ctx, 90);
	mipi_dsi_dcs_set_display_on_multi(&dsi_ctx);
	mipi_dsi_usleep_range(&dsi_ctx, 5000, 6000);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x51, 0x00, 0x00);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x53, 0x2c);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x55, 0x00);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x35, 0x00);
	mipi_dsi_msleep(&dsi_ctx, 20);

	return dsi_ctx.accum_err;
}

static int boe_ft8165_off(struct boe_ft8165 *ctx)
{
	struct mipi_dsi_multi_context dsi_ctx = { .dsi = ctx->dsi };

	mipi_dsi_dcs_set_display_off_multi(&dsi_ctx);
	mipi_dsi_msleep(&dsi_ctx, 20);
	mipi_dsi_dcs_enter_sleep_mode_multi(&dsi_ctx);
	mipi_dsi_msleep(&dsi_ctx, 200);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x00, 0x00);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xf7,
					 0x5a, 0xa5, 0x95, 0x27);
	mipi_dsi_dcs_write_seq_multi(&dsi_ctx, 0x00, 0x00);
	mipi_dsi_dcs_write_seq_multi(&dsi_ctx, 0xff, 0x87, 0x19, 0x01);
	mipi_dsi_dcs_write_seq_multi(&dsi_ctx, 0x00, 0x80);
	mipi_dsi_dcs_write_seq_multi(&dsi_ctx, 0xff, 0x87, 0x19);
	mipi_dsi_dcs_write_seq_multi(&dsi_ctx, 0x00, 0x00);
	mipi_dsi_dcs_write_seq_multi(&dsi_ctx, 0xff, 0x00, 0x00, 0x00);

	return dsi_ctx.accum_err;
}

/*
 * The touch controller is part of this display IC. To let it wake the screen
 * (double tap), turning the panel off only puts it to sleep: supplies and
 * reset stay as they are, and prepare() resets and initialises it again.
 * Measured on the A11, the screen-off current is the same either way.
 */
static bool keep_powered = true;
module_param(keep_powered, bool, 0644);
MODULE_PARM_DESC(keep_powered, "Keep the panel powered (asleep) while off, so touch can wake it");

static int boe_ft8165_sleep(struct boe_ft8165 *ctx)
{
	struct mipi_dsi_multi_context dsi_ctx = { .dsi = ctx->dsi };

	mipi_dsi_dcs_set_display_off_multi(&dsi_ctx);
	mipi_dsi_msleep(&dsi_ctx, 20);
	mipi_dsi_dcs_enter_sleep_mode_multi(&dsi_ctx);
	mipi_dsi_msleep(&dsi_ctx, 120);

	return dsi_ctx.accum_err;
}

static int boe_ft8165_prepare(struct drm_panel *panel)
{
	struct boe_ft8165 *ctx = to_boe_ft8165(panel);
	struct device *dev = &ctx->dsi->dev;
	int ret;

	if (!ctx->powered) {
		ret = regulator_bulk_enable(ARRAY_SIZE(ctx->supplies), ctx->supplies);
		if (ret < 0) {
			dev_err(dev, "Failed to enable regulators: %d\n", ret);
			return ret;
		}
		ctx->powered = true;
		usleep_range(10000, 11000);
	}

	boe_ft8165_reset(ctx);

	ret = boe_ft8165_on(ctx);
	if (ret < 0) {
		dev_err(dev, "Failed to initialize panel: %d\n", ret);
		gpiod_set_value_cansleep(ctx->reset_gpio, 1);
		regulator_bulk_disable(ARRAY_SIZE(ctx->supplies), ctx->supplies);
		ctx->powered = false;
		return ret;
	}

	return 0;
}

static int boe_ft8165_unprepare(struct drm_panel *panel)
{
	struct boe_ft8165 *ctx = to_boe_ft8165(panel);
	struct device *dev = &ctx->dsi->dev;
	int ret;

	if (keep_powered) {
		ret = boe_ft8165_sleep(ctx);
		if (ret < 0)
			dev_err(dev, "Failed to put panel to sleep: %d\n", ret);
		return 0;
	}

	ret = boe_ft8165_off(ctx);
	if (ret < 0)
		dev_err(dev, "Failed to un-initialize panel: %d\n", ret);

	gpiod_set_value_cansleep(ctx->reset_gpio, 1);
	regulator_bulk_disable(ARRAY_SIZE(ctx->supplies), ctx->supplies);
	ctx->powered = false;

	return 0;
}

static const struct drm_display_mode boe_ft8165_mode = {
	.clock = (720 + 306 + 6 + 300) * (1560 + 120 + 20 + 21) * 60 / 1000,
	.hdisplay = 720,
	.hsync_start = 720 + 306,
	.hsync_end = 720 + 306 + 6,
	.htotal = 720 + 306 + 6 + 300,
	.vdisplay = 1560,
	.vsync_start = 1560 + 120,
	.vsync_end = 1560 + 120 + 20,
	.vtotal = 1560 + 120 + 20 + 21,
	.width_mm = 68,
	.height_mm = 148,
	.type = DRM_MODE_TYPE_DRIVER,
};

static int boe_ft8165_get_modes(struct drm_panel *panel,
				struct drm_connector *connector)
{
	return drm_connector_helper_get_modes_fixed(connector, &boe_ft8165_mode);
}

static const struct drm_panel_funcs boe_ft8165_panel_funcs = {
	.prepare = boe_ft8165_prepare,
	.unprepare = boe_ft8165_unprepare,
	.get_modes = boe_ft8165_get_modes,
};

static int boe_ft8165_bl_update_status(struct backlight_device *bl)
{
	struct mipi_dsi_device *dsi = bl_get_data(bl);
	u16 brightness = backlight_get_brightness(bl);
	int ret;

	dsi->mode_flags &= ~MIPI_DSI_MODE_LPM;
	ret = mipi_dsi_dcs_set_display_brightness_large(dsi, brightness);
	dsi->mode_flags |= MIPI_DSI_MODE_LPM;

	return ret < 0 ? ret : 0;
}

static const struct backlight_ops boe_ft8165_bl_ops = {
	.update_status = boe_ft8165_bl_update_status,
	/*
	 * No .get_brightness: the panel doesn't answer the DCS brightness read
	 * ("Invalid response cmd"), so actual_brightness failed and userspace
	 * (Phosh) restored a bogus level after blanking. The core then reports
	 * the last level set.
	 */
};

static struct backlight_device *
boe_ft8165_create_backlight(struct mipi_dsi_device *dsi)
{
	struct device *dev = &dsi->dev;
	const struct backlight_properties props = {
		.type = BACKLIGHT_RAW,
		.brightness = 4095,
		.max_brightness = 4095,
	};

	return devm_backlight_device_register(dev, dev_name(dev), dev, dsi,
					      &boe_ft8165_bl_ops, &props);
}

static int boe_ft8165_probe(struct mipi_dsi_device *dsi)
{
	struct device *dev = &dsi->dev;
	struct boe_ft8165 *ctx;
	int ret;

	ctx = devm_drm_panel_alloc(dev, struct boe_ft8165, panel,
				   &boe_ft8165_panel_funcs,
				   DRM_MODE_CONNECTOR_DSI);
	if (IS_ERR(ctx))
		return PTR_ERR(ctx);

	ctx->supplies[0].supply = "vdd";
	ctx->supplies[1].supply = "vddio";
	ret = devm_regulator_bulk_get(dev, ARRAY_SIZE(ctx->supplies),
				      ctx->supplies);
	if (ret < 0)
		return dev_err_probe(dev, ret, "Failed to get regulators\n");

	ctx->reset_gpio = devm_gpiod_get(dev, "reset", GPIOD_OUT_HIGH);
	if (IS_ERR(ctx->reset_gpio))
		return dev_err_probe(dev, PTR_ERR(ctx->reset_gpio),
				     "Failed to get reset-gpios\n");

	ctx->dsi = dsi;
	mipi_dsi_set_drvdata(dsi, ctx);

	dsi->lanes = 3;
	dsi->format = MIPI_DSI_FMT_RGB888;
	dsi->mode_flags = MIPI_DSI_MODE_VIDEO | MIPI_DSI_MODE_VIDEO_BURST |
			  MIPI_DSI_MODE_VIDEO_HSE | MIPI_DSI_MODE_NO_EOT_PACKET |
			  MIPI_DSI_CLOCK_NON_CONTINUOUS | MIPI_DSI_MODE_LPM;

	ctx->panel.prepare_prev_first = true;

	ctx->panel.backlight = boe_ft8165_create_backlight(dsi);
	if (IS_ERR(ctx->panel.backlight))
		return dev_err_probe(dev, PTR_ERR(ctx->panel.backlight),
				     "Failed to create backlight\n");

	drm_panel_add(&ctx->panel);

	ret = mipi_dsi_attach(dsi);
	if (ret < 0) {
		dev_err_probe(dev, ret, "Failed to attach to DSI host\n");
		drm_panel_remove(&ctx->panel);
		return ret;
	}

	return 0;
}

static void boe_ft8165_remove(struct mipi_dsi_device *dsi)
{
	struct boe_ft8165 *ctx = mipi_dsi_get_drvdata(dsi);
	int ret;

	ret = mipi_dsi_detach(dsi);
	if (ret < 0)
		dev_err(&dsi->dev, "Failed to detach from DSI host: %d\n", ret);

	drm_panel_remove(&ctx->panel);

	/* Left powered by a keep_powered unprepare. */
	if (ctx->powered) {
		gpiod_set_value_cansleep(ctx->reset_gpio, 1);
		regulator_bulk_disable(ARRAY_SIZE(ctx->supplies), ctx->supplies);
		ctx->powered = false;
	}
}

static const struct of_device_id boe_ft8165_of_match[] = {
	{ .compatible = "boe,ft8165" },
	{ /* sentinel */ }
};
MODULE_DEVICE_TABLE(of, boe_ft8165_of_match);

static struct mipi_dsi_driver boe_ft8165_driver = {
	.probe = boe_ft8165_probe,
	.remove = boe_ft8165_remove,
	.driver = {
		.name = "panel-boe-ft8165",
		.of_match_table = boe_ft8165_of_match,
	},
};
module_mipi_dsi_driver(boe_ft8165_driver);

MODULE_AUTHOR("linux-mdss-dsi-panel-driver-generator");
MODULE_DESCRIPTION("DRM driver for boe ft8165 720p video mode dsi panel");
MODULE_LICENSE("GPL");
