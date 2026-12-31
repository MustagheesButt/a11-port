// SPDX-License-Identifier: GPL-2.0-only
// Copyright (c) 2013, The Linux Foundation. All rights reserved.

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
	.width_mm = 0,
	.height_mm = 0,
	.type = DRM_MODE_TYPE_DRIVER,
};

static const struct panel_desc_dsi boe_ft8165 = {
	.desc = {
		.modes = &boe_ft8165_mode,
		.num_modes = 1,
		.bpc = 8,
		.size = {
			.width = 0,
			.height = 0,
		},
		.connector_type = DRM_MODE_CONNECTOR_DSI,
	},
	.flags = MIPI_DSI_MODE_VIDEO | MIPI_DSI_MODE_VIDEO_BURST |
		 MIPI_DSI_MODE_VIDEO_HSE | MIPI_DSI_MODE_NO_EOT_PACKET |
		 MIPI_DSI_CLOCK_NON_CONTINUOUS | MIPI_DSI_MODE_LPM,
	.format = MIPI_DSI_FMT_RGB888,
	.lanes = 3,
};
