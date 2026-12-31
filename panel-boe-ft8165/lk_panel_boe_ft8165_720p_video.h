// SPDX-License-Identifier: GPL-2.0-only
// Copyright (c) 2026 FIXME
// Generated with linux-mdss-dsi-panel-driver-generator from vendor device tree:
//   Copyright (c) 2014, The Linux Foundation. All rights reserved. (FIXME)

#ifndef _PANEL_BOE_FT8165_720P_VIDEO_H_
#define _PANEL_BOE_FT8165_720P_VIDEO_H_

#include <mipi_dsi.h>
#include <panel_display.h>
#include <panel.h>
#include <string.h>

static struct panel_config boe_ft8165_720p_video_panel_data = {
	.panel_node_id = "qcom,mdss_dsi_boe_ft8165_720p_video",
	.panel_controller = "dsi:0:",
	.panel_compatible = "qcom,mdss-dsi-panel",
	.panel_type = 0,
	.panel_destination = "DISPLAY_1",
	/* .panel_orientation not supported yet */
	.panel_framerate = 60,
	.panel_lp11_init = 1,
	.panel_init_delay = 20000,
};

static struct panel_resolution boe_ft8165_720p_video_panel_res = {
	.panel_width = 720,
	.panel_height = 1560,
	.hfront_porch = 306,
	.hback_porch = 300,
	.hpulse_width = 6,
	.hsync_skew = 0,
	.vfront_porch = 120,
	.vback_porch = 21,
	.vpulse_width = 20,
	/* Borders not supported yet */
};

static struct color_info boe_ft8165_720p_video_color = {
	.color_format = 24,
	.color_order = DSI_RGB_SWAP_RGB,
	.underflow_color = 0xff,
	/* Borders and pixel packing not supported yet */
};

static char boe_ft8165_720p_video_on_cmd_0[] = {
	0x02, 0x00, 0x29, 0xc0, 0x00, 0x00, 0xff, 0xff
};
static char boe_ft8165_720p_video_on_cmd_1[] = {
	0x04, 0x00, 0x29, 0xc0, 0xff, 0x87, 0x19, 0x01
};
static char boe_ft8165_720p_video_on_cmd_2[] = {
	0x02, 0x00, 0x29, 0xc0, 0x00, 0x80, 0xff, 0xff
};
static char boe_ft8165_720p_video_on_cmd_3[] = {
	0x03, 0x00, 0x29, 0xc0, 0xff, 0x87, 0x19, 0xff
};
static char boe_ft8165_720p_video_on_cmd_4[] = {
	0x02, 0x00, 0x29, 0xc0, 0x00, 0x90, 0xff, 0xff
};
static char boe_ft8165_720p_video_on_cmd_5[] = {
	0x02, 0x00, 0x29, 0xc0, 0xff, 0xa0, 0xff, 0xff
};
static char boe_ft8165_720p_video_on_cmd_6[] = {
	0x02, 0x00, 0x29, 0xc0, 0x00, 0xa1, 0xff, 0xff
};
static char boe_ft8165_720p_video_on_cmd_7[] = {
	0x05, 0x00, 0x29, 0xc0, 0xb3, 0x02, 0xd0, 0x06,
	0x18, 0xff, 0xff, 0xff
};
static char boe_ft8165_720p_video_on_cmd_8[] = {
	0x02, 0x00, 0x29, 0xc0, 0x00, 0xa5, 0xff, 0xff
};
static char boe_ft8165_720p_video_on_cmd_9[] = {
	0x02, 0x00, 0x29, 0xc0, 0xb3, 0x40, 0xff, 0xff
};
static char boe_ft8165_720p_video_on_cmd_10[] = {
	0x02, 0x00, 0x29, 0xc0, 0x00, 0xa6, 0xff, 0xff
};
static char boe_ft8165_720p_video_on_cmd_11[] = {
	0x02, 0x00, 0x29, 0xc0, 0xb3, 0xf8, 0xff, 0xff
};
static char boe_ft8165_720p_video_on_cmd_12[] = {
	0x02, 0x00, 0x29, 0xc0, 0x00, 0x85, 0xff, 0xff
};
static char boe_ft8165_720p_video_on_cmd_13[] = {
	0x02, 0x00, 0x29, 0xc0, 0xa7, 0x03, 0xff, 0xff
};
static char boe_ft8165_720p_video_on_cmd_14[] = {
	0x02, 0x00, 0x29, 0xc0, 0x00, 0xd0, 0xff, 0xff
};
static char boe_ft8165_720p_video_on_cmd_15[] = {
	0x02, 0x00, 0x29, 0xc0, 0xc3, 0x46, 0xff, 0xff
};
static char boe_ft8165_720p_video_on_cmd_16[] = {
	0x02, 0x00, 0x29, 0xc0, 0x00, 0xd3, 0xff, 0xff
};
static char boe_ft8165_720p_video_on_cmd_17[] = {
	0x02, 0x00, 0x29, 0xc0, 0xc3, 0x30, 0xff, 0xff
};
static char boe_ft8165_720p_video_on_cmd_18[] = {
	0x02, 0x00, 0x29, 0xc0, 0x00, 0xd4, 0xff, 0xff
};
static char boe_ft8165_720p_video_on_cmd_19[] = {
	0x02, 0x00, 0x29, 0xc0, 0xc3, 0x46, 0xff, 0xff
};
static char boe_ft8165_720p_video_on_cmd_20[] = {
	0x02, 0x00, 0x29, 0xc0, 0x00, 0xd7, 0xff, 0xff
};
static char boe_ft8165_720p_video_on_cmd_21[] = {
	0x02, 0x00, 0x29, 0xc0, 0xc3, 0x30, 0xff, 0xff
};
static char boe_ft8165_720p_video_on_cmd_22[] = {
	0x02, 0x00, 0x29, 0xc0, 0x00, 0xd8, 0xff, 0xff
};
static char boe_ft8165_720p_video_on_cmd_23[] = {
	0x02, 0x00, 0x29, 0xc0, 0xc3, 0x46, 0xff, 0xff
};
static char boe_ft8165_720p_video_on_cmd_24[] = {
	0x02, 0x00, 0x29, 0xc0, 0x00, 0xdb, 0xff, 0xff
};
static char boe_ft8165_720p_video_on_cmd_25[] = {
	0x02, 0x00, 0x29, 0xc0, 0xc3, 0x30, 0xff, 0xff
};
static char boe_ft8165_720p_video_on_cmd_26[] = {
	0x02, 0x00, 0x29, 0xc0, 0x00, 0xca, 0xff, 0xff
};
static char boe_ft8165_720p_video_on_cmd_27[] = {
	0x02, 0x00, 0x29, 0xc0, 0xc0, 0x80, 0xff, 0xff
};
static char boe_ft8165_720p_video_on_cmd_28[] = {
	0x02, 0x00, 0x29, 0xc0, 0x00, 0x80, 0xff, 0xff
};
static char boe_ft8165_720p_video_on_cmd_29[] = {
	0x11, 0x00, 0x29, 0xc0, 0xc2, 0x83, 0x01, 0x01,
	0x81, 0x82, 0x01, 0x01, 0x81, 0x82, 0x00, 0x01,
	0x81, 0x81, 0x00, 0x01, 0x81, 0xff, 0xff, 0xff
};
static char boe_ft8165_720p_video_on_cmd_30[] = {
	0x02, 0x00, 0x29, 0xc0, 0x00, 0x90, 0xff, 0xff
};
static char boe_ft8165_720p_video_on_cmd_31[] = {
	0x11, 0x00, 0x29, 0xc0, 0xc2, 0x80, 0x00, 0x01,
	0x81, 0x01, 0x00, 0x01, 0x81, 0x02, 0x00, 0x01,
	0x81, 0x03, 0x00, 0x01, 0x81, 0xff, 0xff, 0xff
};
static char boe_ft8165_720p_video_on_cmd_32[] = {
	0x02, 0x00, 0x29, 0xc0, 0x00, 0xa0, 0xff, 0xff
};
static char boe_ft8165_720p_video_on_cmd_33[] = {
	0x10, 0x00, 0x29, 0xc0, 0xc2, 0x8a, 0x0a, 0x00,
	0x01, 0x8c, 0x89, 0x0a, 0x00, 0x01, 0x8c, 0x88,
	0x0a, 0x00, 0x01, 0x8c
};
static char boe_ft8165_720p_video_on_cmd_34[] = {
	0x02, 0x00, 0x29, 0xc0, 0x00, 0xb0, 0xff, 0xff
};
static char boe_ft8165_720p_video_on_cmd_35[] = {
	0x10, 0x00, 0x29, 0xc0, 0xc2, 0x87, 0x0a, 0x00,
	0x01, 0x8c, 0x00, 0x00, 0x00, 0x01, 0x81, 0x00,
	0x00, 0x00, 0x01, 0x81
};
static char boe_ft8165_720p_video_on_cmd_36[] = {
	0x02, 0x00, 0x29, 0xc0, 0x00, 0xc0, 0xff, 0xff
};
static char boe_ft8165_720p_video_on_cmd_37[] = {
	0x10, 0x00, 0x29, 0xc0, 0xc2, 0x00, 0x00, 0x00,
	0x01, 0x81, 0x00, 0x00, 0x00, 0x01, 0x81, 0x00,
	0x00, 0x00, 0x01, 0x81
};
static char boe_ft8165_720p_video_on_cmd_38[] = {
	0x02, 0x00, 0x29, 0xc0, 0x00, 0xd0, 0xff, 0xff
};
static char boe_ft8165_720p_video_on_cmd_39[] = {
	0x10, 0x00, 0x29, 0xc0, 0xc2, 0x00, 0x00, 0x00,
	0x01, 0x81, 0x00, 0x00, 0x00, 0x01, 0x81, 0x00,
	0x00, 0x00, 0x01, 0x81
};
static char boe_ft8165_720p_video_on_cmd_40[] = {
	0x02, 0x00, 0x29, 0xc0, 0x00, 0xe0, 0xff, 0xff
};
static char boe_ft8165_720p_video_on_cmd_41[] = {
	0x0f, 0x00, 0x29, 0xc0, 0xc2, 0x33, 0x33, 0x33,
	0x33, 0x33, 0x33, 0x00, 0x00, 0x12, 0x00, 0x0a,
	0x50, 0x01, 0x81, 0xff
};
static char boe_ft8165_720p_video_on_cmd_42[] = {
	0x02, 0x00, 0x29, 0xc0, 0x00, 0xf0, 0xff, 0xff
};
static char boe_ft8165_720p_video_on_cmd_43[] = {
	0x0f, 0x00, 0x29, 0xc0, 0xc2, 0x80, 0x00, 0x50,
	0x05, 0x11, 0x80, 0x00, 0x50, 0x05, 0x11, 0xff,
	0xff, 0xff, 0x01, 0xff
};
static char boe_ft8165_720p_video_on_cmd_44[] = {
	0x02, 0x00, 0x29, 0xc0, 0x00, 0x80, 0xff, 0xff
};
static char boe_ft8165_720p_video_on_cmd_45[] = {
	0x11, 0x00, 0x29, 0xc0, 0xcb, 0xfd, 0xfd, 0xfc,
	0x01, 0xfd, 0x01, 0x01, 0xfd, 0xfe, 0x02, 0xfd,
	0x01, 0xfd, 0xfd, 0x01, 0x01, 0xff, 0xff, 0xff
};
static char boe_ft8165_720p_video_on_cmd_46[] = {
	0x02, 0x00, 0x29, 0xc0, 0x00, 0x90, 0xff, 0xff
};
static char boe_ft8165_720p_video_on_cmd_47[] = {
	0x11, 0x00, 0x29, 0xc0, 0xcb, 0xff, 0x00, 0x00,
	0x00, 0xff, 0x00, 0x00, 0x00, 0xff, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff
};
static char boe_ft8165_720p_video_on_cmd_48[] = {
	0x02, 0x00, 0x29, 0xc0, 0x00, 0xa0, 0xff, 0xff
};
static char boe_ft8165_720p_video_on_cmd_49[] = {
	0x05, 0x00, 0x29, 0xc0, 0xcb, 0x00, 0x00, 0x00,
	0x00, 0xff, 0xff, 0xff
};
static char boe_ft8165_720p_video_on_cmd_50[] = {
	0x02, 0x00, 0x29, 0xc0, 0x00, 0xb0, 0xff, 0xff
};
static char boe_ft8165_720p_video_on_cmd_51[] = {
	0x05, 0x00, 0x29, 0xc0, 0xcb, 0x51, 0x55, 0xa5,
	0x55, 0xff, 0xff, 0xff
};
static char boe_ft8165_720p_video_on_cmd_52[] = {
	0x02, 0x00, 0x29, 0xc0, 0x00, 0xe0, 0xff, 0xff
};
static char boe_ft8165_720p_video_on_cmd_53[] = {
	0x02, 0x00, 0x29, 0xc0, 0xc3, 0x35, 0xff, 0xff
};
static char boe_ft8165_720p_video_on_cmd_54[] = {
	0x02, 0x00, 0x29, 0xc0, 0x00, 0xe4, 0xff, 0xff
};
static char boe_ft8165_720p_video_on_cmd_55[] = {
	0x02, 0x00, 0x29, 0xc0, 0xc3, 0x35, 0xff, 0xff
};
static char boe_ft8165_720p_video_on_cmd_56[] = {
	0x02, 0x00, 0x29, 0xc0, 0x00, 0xe8, 0xff, 0xff
};
static char boe_ft8165_720p_video_on_cmd_57[] = {
	0x02, 0x00, 0x29, 0xc0, 0xc3, 0x35, 0xff, 0xff
};
static char boe_ft8165_720p_video_on_cmd_58[] = {
	0x02, 0x00, 0x29, 0xc0, 0x00, 0x80, 0xff, 0xff
};
static char boe_ft8165_720p_video_on_cmd_59[] = {
	0x11, 0x00, 0x29, 0xc0, 0xcc, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x26, 0x29, 0x24,
	0x04, 0x04, 0x18, 0x17, 0x16, 0xff, 0xff, 0xff
};
static char boe_ft8165_720p_video_on_cmd_60[] = {
	0x02, 0x00, 0x29, 0xc0, 0x00, 0x90, 0xff, 0xff
};
static char boe_ft8165_720p_video_on_cmd_61[] = {
	0x09, 0x00, 0x29, 0xc0, 0xcc, 0x07, 0x09, 0x01,
	0x25, 0x25, 0x22, 0x24, 0x03, 0xff, 0xff, 0xff
};
static char boe_ft8165_720p_video_on_cmd_62[] = {
	0x02, 0x00, 0x29, 0xc0, 0x00, 0x80, 0xff, 0xff
};
static char boe_ft8165_720p_video_on_cmd_63[] = {
	0x11, 0x00, 0x29, 0xc0, 0xcd, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x26, 0x29, 0x24,
	0x04, 0x04, 0x18, 0x17, 0x16, 0xff, 0xff, 0xff
};
static char boe_ft8165_720p_video_on_cmd_64[] = {
	0x02, 0x00, 0x29, 0xc0, 0x00, 0x90, 0xff, 0xff
};
static char boe_ft8165_720p_video_on_cmd_65[] = {
	0x09, 0x00, 0x29, 0xc0, 0xcd, 0x06, 0x08, 0x01,
	0x25, 0x25, 0x22, 0x24, 0x02, 0xff, 0xff, 0xff
};
static char boe_ft8165_720p_video_on_cmd_66[] = {
	0x02, 0x00, 0x29, 0xc0, 0x00, 0xa0, 0xff, 0xff
};
static char boe_ft8165_720p_video_on_cmd_67[] = {
	0x11, 0x00, 0x29, 0xc0, 0xcc, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x26, 0x29, 0x24,
	0x04, 0x04, 0x18, 0x17, 0x16, 0xff, 0xff, 0xff
};
static char boe_ft8165_720p_video_on_cmd_68[] = {
	0x02, 0x00, 0x29, 0xc0, 0x00, 0xb0, 0xff, 0xff
};
static char boe_ft8165_720p_video_on_cmd_69[] = {
	0x09, 0x00, 0x29, 0xc0, 0xcc, 0x08, 0x06, 0x01,
	0x25, 0x25, 0x24, 0x23, 0x02, 0xff, 0xff, 0xff
};
static char boe_ft8165_720p_video_on_cmd_70[] = {
	0x02, 0x00, 0x29, 0xc0, 0x00, 0xa0, 0xff, 0xff
};
static char boe_ft8165_720p_video_on_cmd_71[] = {
	0x11, 0x00, 0x29, 0xc0, 0xcd, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x26, 0x29, 0x24,
	0x04, 0x04, 0x18, 0x17, 0x16, 0xff, 0xff, 0xff
};
static char boe_ft8165_720p_video_on_cmd_72[] = {
	0x02, 0x00, 0x29, 0xc0, 0x00, 0xb0, 0xff, 0xff
};
static char boe_ft8165_720p_video_on_cmd_73[] = {
	0x09, 0x00, 0x29, 0xc0, 0xcd, 0x09, 0x07, 0x01,
	0x25, 0x25, 0x24, 0x23, 0x03, 0xff, 0xff, 0xff
};
static char boe_ft8165_720p_video_on_cmd_74[] = {
	0x02, 0x00, 0x29, 0xc0, 0x00, 0x80, 0xff, 0xff
};
static char boe_ft8165_720p_video_on_cmd_75[] = {
	0x07, 0x00, 0x29, 0xc0, 0xc0, 0x00, 0xb0, 0x00,
	0x50, 0x00, 0x10, 0xff
};
static char boe_ft8165_720p_video_on_cmd_76[] = {
	0x02, 0x00, 0x29, 0xc0, 0x00, 0xa0, 0xff, 0xff
};
static char boe_ft8165_720p_video_on_cmd_77[] = {
	0x07, 0x00, 0x29, 0xc0, 0xc0, 0x01, 0x7d, 0x00,
	0x2d, 0x00, 0x10, 0xff
};
static char boe_ft8165_720p_video_on_cmd_78[] = {
	0x02, 0x00, 0x29, 0xc0, 0x00, 0xb0, 0xff, 0xff
};
static char boe_ft8165_720p_video_on_cmd_79[] = {
	0x06, 0x00, 0x29, 0xc0, 0xc0, 0x00, 0xb0, 0x01,
	0xaf, 0x10, 0xff, 0xff
};
static char boe_ft8165_720p_video_on_cmd_80[] = {
	0x02, 0x00, 0x29, 0xc0, 0x00, 0xc1, 0xff, 0xff
};
static char boe_ft8165_720p_video_on_cmd_81[] = {
	0x09, 0x00, 0x29, 0xc0, 0xc0, 0x00, 0xfa, 0x00,
	0xc5, 0x00, 0xa7, 0x01, 0x27, 0xff, 0xff, 0xff
};
static char boe_ft8165_720p_video_on_cmd_82[] = {
	0x02, 0x00, 0x29, 0xc0, 0x00, 0xd7, 0xff, 0xff
};
static char boe_ft8165_720p_video_on_cmd_83[] = {
	0x07, 0x00, 0x29, 0xc0, 0xc0, 0x00, 0xa7, 0x00,
	0x53, 0x00, 0x10, 0xff
};
static char boe_ft8165_720p_video_on_cmd_84[] = {
	0x02, 0x00, 0x29, 0xc0, 0x00, 0xa5, 0xff, 0xff
};
static char boe_ft8165_720p_video_on_cmd_85[] = {
	0x05, 0x00, 0x29, 0xc0, 0xc1, 0x00, 0x37, 0x00,
	0x02, 0xff, 0xff, 0xff
};
static char boe_ft8165_720p_video_on_cmd_86[] = {
	0x02, 0x00, 0x29, 0xc0, 0x00, 0x82, 0xff, 0xff
};
static char boe_ft8165_720p_video_on_cmd_87[] = {
	0x0e, 0x00, 0x29, 0xc0, 0xce, 0x01, 0x09, 0x00,
	0x90, 0x00, 0x90, 0x00, 0x60, 0x00, 0x60, 0x0d,
	0x0e, 0x09, 0xff, 0xff
};
static char boe_ft8165_720p_video_on_cmd_88[] = {
	0x02, 0x00, 0x29, 0xc0, 0x00, 0x90, 0xff, 0xff
};
static char boe_ft8165_720p_video_on_cmd_89[] = {
	0x09, 0x00, 0x29, 0xc0, 0xce, 0x00, 0x82, 0x0d,
	0x5c, 0x00, 0x82, 0x80, 0x09, 0xff, 0xff, 0xff
};
static char boe_ft8165_720p_video_on_cmd_90[] = {
	0x02, 0x00, 0x29, 0xc0, 0x00, 0xa0, 0xff, 0xff
};
static char boe_ft8165_720p_video_on_cmd_91[] = {
	0x04, 0x00, 0x29, 0xc0, 0xce, 0x00, 0x00, 0x00
};
static char boe_ft8165_720p_video_on_cmd_92[] = {
	0x02, 0x00, 0x29, 0xc0, 0x00, 0xb0, 0xff, 0xff
};
static char boe_ft8165_720p_video_on_cmd_93[] = {
	0x04, 0x00, 0x29, 0xc0, 0xce, 0x11, 0x00, 0x00
};
static char boe_ft8165_720p_video_on_cmd_94[] = {
	0x02, 0x00, 0x29, 0xc0, 0x00, 0xd1, 0xff, 0xff
};
static char boe_ft8165_720p_video_on_cmd_95[] = {
	0x08, 0x00, 0x29, 0xc0, 0xce, 0x00, 0x0a, 0x01,
	0x01, 0x00, 0x41, 0x01
};
static char boe_ft8165_720p_video_on_cmd_96[] = {
	0x02, 0x00, 0x29, 0xc0, 0x00, 0xe1, 0xff, 0xff
};
static char boe_ft8165_720p_video_on_cmd_97[] = {
	0x0c, 0x00, 0x29, 0xc0, 0xce, 0x08, 0x02, 0x15,
	0x02, 0x15, 0x02, 0x15, 0x00, 0x1e, 0x00, 0x44
};
static char boe_ft8165_720p_video_on_cmd_98[] = {
	0x02, 0x00, 0x29, 0xc0, 0x00, 0xf1, 0xff, 0xff
};
static char boe_ft8165_720p_video_on_cmd_99[] = {
	0x0a, 0x00, 0x29, 0xc0, 0xce, 0x0f, 0x07, 0x0a,
	0x01, 0x43, 0x02, 0x10, 0x01, 0xce, 0xff, 0xff
};
static char boe_ft8165_720p_video_on_cmd_100[] = {
	0x02, 0x00, 0x29, 0xc0, 0x00, 0xb0, 0xff, 0xff
};
static char boe_ft8165_720p_video_on_cmd_101[] = {
	0x05, 0x00, 0x29, 0xc0, 0xcf, 0x00, 0x00, 0x48,
	0x4c, 0xff, 0xff, 0xff
};
static char boe_ft8165_720p_video_on_cmd_102[] = {
	0x02, 0x00, 0x29, 0xc0, 0x00, 0xb5, 0xff, 0xff
};
static char boe_ft8165_720p_video_on_cmd_103[] = {
	0x05, 0x00, 0x29, 0xc0, 0xcf, 0x03, 0x03, 0x18,
	0x1c, 0xff, 0xff, 0xff
};
static char boe_ft8165_720p_video_on_cmd_104[] = {
	0x02, 0x00, 0x29, 0xc0, 0x00, 0xc0, 0xff, 0xff
};
static char boe_ft8165_720p_video_on_cmd_105[] = {
	0x05, 0x00, 0x29, 0xc0, 0xcf, 0x05, 0x05, 0xdc,
	0xe0, 0xff, 0xff, 0xff
};
static char boe_ft8165_720p_video_on_cmd_106[] = {
	0x02, 0x00, 0x29, 0xc0, 0x00, 0xc5, 0xff, 0xff
};
static char boe_ft8165_720p_video_on_cmd_107[] = {
	0x05, 0x00, 0x29, 0xc0, 0xcf, 0x00, 0x00, 0x08,
	0x0c, 0xff, 0xff, 0xff
};
static char boe_ft8165_720p_video_on_cmd_108[] = {
	0x02, 0x00, 0x29, 0xc0, 0x00, 0x90, 0xff, 0xff
};
static char boe_ft8165_720p_video_on_cmd_109[] = {
	0x07, 0x00, 0x29, 0xc0, 0xc0, 0x00, 0xb0, 0x00,
	0x50, 0x00, 0x10, 0xff
};
static char boe_ft8165_720p_video_on_cmd_110[] = {
	0x02, 0x00, 0x29, 0xc0, 0x00, 0x82, 0xff, 0xff
};
static char boe_ft8165_720p_video_on_cmd_111[] = {
	0x02, 0x00, 0x29, 0xc0, 0xcf, 0x06, 0xff, 0xff
};
static char boe_ft8165_720p_video_on_cmd_112[] = {
	0x02, 0x00, 0x29, 0xc0, 0x00, 0x84, 0xff, 0xff
};
static char boe_ft8165_720p_video_on_cmd_113[] = {
	0x02, 0x00, 0x29, 0xc0, 0xcf, 0x06, 0xff, 0xff
};
static char boe_ft8165_720p_video_on_cmd_114[] = {
	0x02, 0x00, 0x29, 0xc0, 0x00, 0x87, 0xff, 0xff
};
static char boe_ft8165_720p_video_on_cmd_115[] = {
	0x02, 0x00, 0x29, 0xc0, 0xcf, 0x06, 0xff, 0xff
};
static char boe_ft8165_720p_video_on_cmd_116[] = {
	0x02, 0x00, 0x29, 0xc0, 0x00, 0x89, 0xff, 0xff
};
static char boe_ft8165_720p_video_on_cmd_117[] = {
	0x02, 0x00, 0x29, 0xc0, 0xcf, 0x06, 0xff, 0xff
};
static char boe_ft8165_720p_video_on_cmd_118[] = {
	0x02, 0x00, 0x29, 0xc0, 0x00, 0x8a, 0xff, 0xff
};
static char boe_ft8165_720p_video_on_cmd_119[] = {
	0x02, 0x00, 0x29, 0xc0, 0xcf, 0x07, 0xff, 0xff
};
static char boe_ft8165_720p_video_on_cmd_120[] = {
	0x02, 0x00, 0x29, 0xc0, 0x00, 0x8b, 0xff, 0xff
};
static char boe_ft8165_720p_video_on_cmd_121[] = {
	0x02, 0x00, 0x29, 0xc0, 0xcf, 0x00, 0xff, 0xff
};
static char boe_ft8165_720p_video_on_cmd_122[] = {
	0x02, 0x00, 0x29, 0xc0, 0x00, 0x8c, 0xff, 0xff
};
static char boe_ft8165_720p_video_on_cmd_123[] = {
	0x02, 0x00, 0x29, 0xc0, 0xcf, 0x06, 0xff, 0xff
};
static char boe_ft8165_720p_video_on_cmd_124[] = {
	0x02, 0x00, 0x29, 0xc0, 0x00, 0x92, 0xff, 0xff
};
static char boe_ft8165_720p_video_on_cmd_125[] = {
	0x02, 0x00, 0x29, 0xc0, 0xcf, 0x06, 0xff, 0xff
};
static char boe_ft8165_720p_video_on_cmd_126[] = {
	0x02, 0x00, 0x29, 0xc0, 0x00, 0x94, 0xff, 0xff
};
static char boe_ft8165_720p_video_on_cmd_127[] = {
	0x02, 0x00, 0x29, 0xc0, 0xcf, 0x06, 0xff, 0xff
};
static char boe_ft8165_720p_video_on_cmd_128[] = {
	0x02, 0x00, 0x29, 0xc0, 0x00, 0x97, 0xff, 0xff
};
static char boe_ft8165_720p_video_on_cmd_129[] = {
	0x02, 0x00, 0x29, 0xc0, 0xcf, 0x06, 0xff, 0xff
};
static char boe_ft8165_720p_video_on_cmd_130[] = {
	0x02, 0x00, 0x29, 0xc0, 0x00, 0x99, 0xff, 0xff
};
static char boe_ft8165_720p_video_on_cmd_131[] = {
	0x02, 0x00, 0x29, 0xc0, 0xcf, 0x06, 0xff, 0xff
};
static char boe_ft8165_720p_video_on_cmd_132[] = {
	0x02, 0x00, 0x29, 0xc0, 0x00, 0x9a, 0xff, 0xff
};
static char boe_ft8165_720p_video_on_cmd_133[] = {
	0x02, 0x00, 0x29, 0xc0, 0xcf, 0x07, 0xff, 0xff
};
static char boe_ft8165_720p_video_on_cmd_134[] = {
	0x02, 0x00, 0x29, 0xc0, 0x00, 0x9b, 0xff, 0xff
};
static char boe_ft8165_720p_video_on_cmd_135[] = {
	0x02, 0x00, 0x29, 0xc0, 0xcf, 0x00, 0xff, 0xff
};
static char boe_ft8165_720p_video_on_cmd_136[] = {
	0x02, 0x00, 0x29, 0xc0, 0x00, 0x9c, 0xff, 0xff
};
static char boe_ft8165_720p_video_on_cmd_137[] = {
	0x02, 0x00, 0x29, 0xc0, 0xcf, 0x06, 0xff, 0xff
};
static char boe_ft8165_720p_video_on_cmd_138[] = {
	0x02, 0x00, 0x29, 0xc0, 0x00, 0xa0, 0xff, 0xff
};
static char boe_ft8165_720p_video_on_cmd_139[] = {
	0x02, 0x00, 0x29, 0xc0, 0xcf, 0x24, 0xff, 0xff
};
static char boe_ft8165_720p_video_on_cmd_140[] = {
	0x02, 0x00, 0x29, 0xc0, 0x00, 0xa2, 0xff, 0xff
};
static char boe_ft8165_720p_video_on_cmd_141[] = {
	0x02, 0x00, 0x29, 0xc0, 0xcf, 0x06, 0xff, 0xff
};
static char boe_ft8165_720p_video_on_cmd_142[] = {
	0x02, 0x00, 0x29, 0xc0, 0x00, 0xa4, 0xff, 0xff
};
static char boe_ft8165_720p_video_on_cmd_143[] = {
	0x02, 0x00, 0x29, 0xc0, 0xcf, 0x06, 0xff, 0xff
};
static char boe_ft8165_720p_video_on_cmd_144[] = {
	0x02, 0x00, 0x29, 0xc0, 0x00, 0xa7, 0xff, 0xff
};
static char boe_ft8165_720p_video_on_cmd_145[] = {
	0x02, 0x00, 0x29, 0xc0, 0xcf, 0x06, 0xff, 0xff
};
static char boe_ft8165_720p_video_on_cmd_146[] = {
	0x02, 0x00, 0x29, 0xc0, 0x00, 0xa9, 0xff, 0xff
};
static char boe_ft8165_720p_video_on_cmd_147[] = {
	0x02, 0x00, 0x29, 0xc0, 0xcf, 0x06, 0xff, 0xff
};
static char boe_ft8165_720p_video_on_cmd_148[] = {
	0x02, 0x00, 0x29, 0xc0, 0x00, 0x87, 0xff, 0xff
};
static char boe_ft8165_720p_video_on_cmd_149[] = {
	0x02, 0x00, 0x29, 0xc0, 0xa4, 0x0f, 0xff, 0xff
};
static char boe_ft8165_720p_video_on_cmd_150[] = {
	0x02, 0x00, 0x29, 0xc0, 0x00, 0x89, 0xff, 0xff
};
static char boe_ft8165_720p_video_on_cmd_151[] = {
	0x02, 0x00, 0x29, 0xc0, 0xa4, 0x0f, 0xff, 0xff
};
static char boe_ft8165_720p_video_on_cmd_152[] = {
	0x02, 0x00, 0x29, 0xc0, 0x00, 0x8d, 0xff, 0xff
};
static char boe_ft8165_720p_video_on_cmd_153[] = {
	0x02, 0x00, 0x29, 0xc0, 0xa4, 0x0f, 0xff, 0xff
};
static char boe_ft8165_720p_video_on_cmd_154[] = {
	0x02, 0x00, 0x29, 0xc0, 0x00, 0x8f, 0xff, 0xff
};
static char boe_ft8165_720p_video_on_cmd_155[] = {
	0x02, 0x00, 0x29, 0xc0, 0xa4, 0x0f, 0xff, 0xff
};
static char boe_ft8165_720p_video_on_cmd_156[] = {
	0x02, 0x00, 0x29, 0xc0, 0x00, 0x85, 0xff, 0xff
};
static char boe_ft8165_720p_video_on_cmd_157[] = {
	0x02, 0x00, 0x29, 0xc0, 0xa7, 0x00, 0xff, 0xff
};
static char boe_ft8165_720p_video_on_cmd_158[] = {
	0x02, 0x00, 0x29, 0xc0, 0x00, 0xe8, 0xff, 0xff
};
static char boe_ft8165_720p_video_on_cmd_159[] = {
	0x02, 0x00, 0x29, 0xc0, 0xc0, 0x40, 0xff, 0xff
};
static char boe_ft8165_720p_video_on_cmd_160[] = {
	0x02, 0x00, 0x29, 0xc0, 0x00, 0x85, 0xff, 0xff
};
static char boe_ft8165_720p_video_on_cmd_161[] = {
	0x02, 0x00, 0x29, 0xc0, 0xc4, 0x1e, 0xff, 0xff
};
static char boe_ft8165_720p_video_on_cmd_162[] = {
	0x02, 0x00, 0x29, 0xc0, 0x00, 0x00, 0xff, 0xff
};
static char boe_ft8165_720p_video_on_cmd_163[] = {
	0x29, 0x00, 0x29, 0xc0, 0xe1, 0x00, 0x01, 0x05,
	0x0c, 0x28, 0x19, 0x22, 0x29, 0x33, 0x92, 0x3b,
	0x42, 0x48, 0x4d, 0xeb, 0x52, 0x5a, 0x62, 0x69,
	0xb6, 0x70, 0x77, 0x7f, 0x88, 0xb9, 0x92, 0x98,
	0x9e, 0xa6, 0x48, 0xae, 0xb9, 0xc7, 0xd1, 0xfd,
	0xda, 0xeb, 0xf7, 0xff, 0x9b, 0xff, 0xff, 0xff
};
static char boe_ft8165_720p_video_on_cmd_164[] = {
	0x02, 0x00, 0x29, 0xc0, 0x00, 0x00, 0xff, 0xff
};
static char boe_ft8165_720p_video_on_cmd_165[] = {
	0x29, 0x00, 0x29, 0xc0, 0xe2, 0x00, 0x01, 0x05,
	0x0b, 0x2b, 0x16, 0x1d, 0x24, 0x2e, 0x62, 0x36,
	0x3d, 0x43, 0x48, 0xeb, 0x4d, 0x55, 0x5d, 0x64,
	0xb6, 0x6b, 0x71, 0x79, 0x82, 0xb9, 0x8c, 0x92,
	0x98, 0xa0, 0x48, 0xa8, 0xb3, 0xc1, 0xcb, 0xfd,
	0xd9, 0xeb, 0xf7, 0xff, 0xdb, 0xff, 0xff, 0xff
};
static char boe_ft8165_720p_video_on_cmd_166[] = {
	0x02, 0x00, 0x29, 0xc0, 0x00, 0x00, 0xff, 0xff
};
static char boe_ft8165_720p_video_on_cmd_167[] = {
	0x29, 0x00, 0x29, 0xc0, 0xe3, 0x00, 0x01, 0x05,
	0x0c, 0x28, 0x19, 0x22, 0x29, 0x33, 0x92, 0x3b,
	0x42, 0x48, 0x4d, 0xeb, 0x52, 0x5a, 0x62, 0x69,
	0xb6, 0x70, 0x77, 0x7f, 0x88, 0xb9, 0x92, 0x98,
	0x9e, 0xa6, 0x48, 0xae, 0xb9, 0xc7, 0xd1, 0xfd,
	0xda, 0xeb, 0xf7, 0xff, 0x9b, 0xff, 0xff, 0xff
};
static char boe_ft8165_720p_video_on_cmd_168[] = {
	0x02, 0x00, 0x29, 0xc0, 0x00, 0x00, 0xff, 0xff
};
static char boe_ft8165_720p_video_on_cmd_169[] = {
	0x29, 0x00, 0x29, 0xc0, 0xe4, 0x00, 0x01, 0x05,
	0x0b, 0x2b, 0x16, 0x1d, 0x24, 0x2e, 0x62, 0x36,
	0x3d, 0x43, 0x48, 0xeb, 0x4d, 0x55, 0x5d, 0x64,
	0xb6, 0x6b, 0x71, 0x79, 0x82, 0xb9, 0x8c, 0x92,
	0x98, 0xa0, 0x48, 0xa8, 0xb3, 0xc1, 0xcb, 0xfd,
	0xd9, 0xeb, 0xf7, 0xff, 0xdb, 0xff, 0xff, 0xff
};
static char boe_ft8165_720p_video_on_cmd_170[] = {
	0x02, 0x00, 0x29, 0xc0, 0x00, 0x00, 0xff, 0xff
};
static char boe_ft8165_720p_video_on_cmd_171[] = {
	0x29, 0x00, 0x29, 0xc0, 0xe5, 0x00, 0x01, 0x05,
	0x0c, 0x28, 0x19, 0x22, 0x29, 0x33, 0x92, 0x3b,
	0x42, 0x48, 0x4d, 0xeb, 0x52, 0x5a, 0x62, 0x69,
	0xb6, 0x70, 0x77, 0x7f, 0x88, 0xb9, 0x92, 0x98,
	0x9e, 0xa6, 0x48, 0xae, 0xb9, 0xc7, 0xd1, 0xfd,
	0xda, 0xeb, 0xf7, 0xff, 0x9b, 0xff, 0xff, 0xff
};
static char boe_ft8165_720p_video_on_cmd_172[] = {
	0x02, 0x00, 0x29, 0xc0, 0x00, 0x00, 0xff, 0xff
};
static char boe_ft8165_720p_video_on_cmd_173[] = {
	0x29, 0x00, 0x29, 0xc0, 0xe6, 0x00, 0x01, 0x05,
	0x0b, 0x2b, 0x16, 0x1d, 0x24, 0x2e, 0x62, 0x36,
	0x3d, 0x43, 0x48, 0xeb, 0x4d, 0x55, 0x5d, 0x64,
	0xb6, 0x6b, 0x71, 0x79, 0x82, 0xb9, 0x8c, 0x92,
	0x98, 0xa0, 0x48, 0xa8, 0xb3, 0xc1, 0xcb, 0xfd,
	0xd9, 0xeb, 0xf7, 0xff, 0xdb, 0xff, 0xff, 0xff
};
static char boe_ft8165_720p_video_on_cmd_174[] = {
	0x02, 0x00, 0x29, 0xc0, 0x00, 0x82, 0xff, 0xff
};
static char boe_ft8165_720p_video_on_cmd_175[] = {
	0x03, 0x00, 0x29, 0xc0, 0xc5, 0x50, 0x50, 0xff
};
static char boe_ft8165_720p_video_on_cmd_176[] = {
	0x02, 0x00, 0x29, 0xc0, 0x00, 0x84, 0xff, 0xff
};
static char boe_ft8165_720p_video_on_cmd_177[] = {
	0x04, 0x00, 0x29, 0xc0, 0xc5, 0x32, 0x32, 0x60
};
static char boe_ft8165_720p_video_on_cmd_178[] = {
	0x02, 0x00, 0x29, 0xc0, 0x00, 0x87, 0xff, 0xff
};
static char boe_ft8165_720p_video_on_cmd_179[] = {
	0x03, 0x00, 0x29, 0xc0, 0xc5, 0x60, 0x0c, 0xff
};
static char boe_ft8165_720p_video_on_cmd_180[] = {
	0x02, 0x00, 0x29, 0xc0, 0x00, 0x00, 0xff, 0xff
};
static char boe_ft8165_720p_video_on_cmd_181[] = {
	0x03, 0x00, 0x29, 0xc0, 0xd8, 0x29, 0x29, 0xff
};
static char boe_ft8165_720p_video_on_cmd_182[] = {
	0x02, 0x00, 0x29, 0xc0, 0x00, 0xa3, 0xff, 0xff
};
static char boe_ft8165_720p_video_on_cmd_183[] = {
	0x02, 0x00, 0x29, 0xc0, 0xc5, 0x19, 0xff, 0xff
};
static char boe_ft8165_720p_video_on_cmd_184[] = {
	0x02, 0x00, 0x29, 0xc0, 0x00, 0xa9, 0xff, 0xff
};
static char boe_ft8165_720p_video_on_cmd_185[] = {
	0x02, 0x00, 0x29, 0xc0, 0xc5, 0x23, 0xff, 0xff
};
static char boe_ft8165_720p_video_on_cmd_186[] = {
	0x02, 0x00, 0x29, 0xc0, 0x00, 0x80, 0xff, 0xff
};
static char boe_ft8165_720p_video_on_cmd_187[] = {
	0x02, 0x00, 0x29, 0xc0, 0xa4, 0x70, 0xff, 0xff
};
static char boe_ft8165_720p_video_on_cmd_188[] = {
	0x02, 0x00, 0x29, 0xc0, 0x00, 0x80, 0xff, 0xff
};
static char boe_ft8165_720p_video_on_cmd_189[] = {
	0x03, 0x00, 0x29, 0xc0, 0xc5, 0x86, 0x86, 0xff
};
static char boe_ft8165_720p_video_on_cmd_190[] = {
	0x02, 0x00, 0x29, 0xc0, 0x00, 0x80, 0xff, 0xff
};
static char boe_ft8165_720p_video_on_cmd_191[] = {
	0x02, 0x00, 0x29, 0xc0, 0xa7, 0x03, 0xff, 0xff
};
static char boe_ft8165_720p_video_on_cmd_192[] = {
	0x02, 0x00, 0x29, 0xc0, 0x00, 0x8c, 0xff, 0xff
};
static char boe_ft8165_720p_video_on_cmd_193[] = {
	0x04, 0x00, 0x29, 0xc0, 0xc3, 0x03, 0x00, 0x30
};
static char boe_ft8165_720p_video_on_cmd_194[] = {
	0x02, 0x00, 0x29, 0xc0, 0x00, 0xb0, 0xff, 0xff
};
static char boe_ft8165_720p_video_on_cmd_195[] = {
	0x02, 0x00, 0x29, 0xc0, 0xf5, 0x00, 0xff, 0xff
};
static char boe_ft8165_720p_video_on_cmd_196[] = {
	0x02, 0x00, 0x29, 0xc0, 0x00, 0x82, 0xff, 0xff
};
static char boe_ft8165_720p_video_on_cmd_197[] = {
	0x03, 0x00, 0x29, 0xc0, 0xa4, 0x29, 0x23, 0xff
};
static char boe_ft8165_720p_video_on_cmd_198[] = {
	0x02, 0x00, 0x29, 0xc0, 0x00, 0x89, 0xff, 0xff
};
static char boe_ft8165_720p_video_on_cmd_199[] = {
	0x04, 0x00, 0x29, 0xc0, 0xc0, 0x03, 0x2a, 0x05
};
static char boe_ft8165_720p_video_on_cmd_200[] = {
	0x02, 0x00, 0x29, 0xc0, 0x00, 0xb0, 0xff, 0xff
};
static char boe_ft8165_720p_video_on_cmd_201[] = {
	0x03, 0x00, 0x29, 0xc0, 0xf3, 0x15, 0xea, 0xff
};
static char boe_ft8165_720p_video_on_cmd_202[] = {
	0x02, 0x00, 0x29, 0xc0, 0x00, 0xcb, 0xff, 0xff
};
static char boe_ft8165_720p_video_on_cmd_203[] = {
	0x02, 0x00, 0x29, 0xc0, 0xc0, 0x19, 0xff, 0xff
};
static char boe_ft8165_720p_video_on_cmd_204[] = {
	0x02, 0x00, 0x29, 0xc0, 0x00, 0xb0, 0xff, 0xff
};
static char boe_ft8165_720p_video_on_cmd_205[] = {
	0x02, 0x00, 0x29, 0xc0, 0xca, 0x01, 0xff, 0xff
};
static char boe_ft8165_720p_video_on_cmd_206[] = {
	0x02, 0x00, 0x29, 0xc0, 0x00, 0xb2, 0xff, 0xff
};
static char boe_ft8165_720p_video_on_cmd_207[] = {
	0x02, 0x00, 0x29, 0xc0, 0xca, 0x0c, 0xff, 0xff
};
static char boe_ft8165_720p_video_on_cmd_208[] = {
	0x02, 0x00, 0x29, 0xc0, 0x00, 0xb5, 0xff, 0xff
};
static char boe_ft8165_720p_video_on_cmd_209[] = {
	0x02, 0x00, 0x29, 0xc0, 0xca, 0x04, 0xff, 0xff
};
static char boe_ft8165_720p_video_on_cmd_210[] = {
	0x02, 0x00, 0x39, 0xc0, 0x00, 0x00, 0xff, 0xff
};
static char boe_ft8165_720p_video_on_cmd_211[] = {
	0x04, 0x00, 0x39, 0xc0, 0xff, 0x00, 0x00, 0x00
};
static char boe_ft8165_720p_video_on_cmd_212[] = {
	0x02, 0x00, 0x39, 0xc0, 0x00, 0x80, 0xff, 0xff
};
static char boe_ft8165_720p_video_on_cmd_213[] = {
	0x03, 0x00, 0x39, 0xc0, 0xff, 0x00, 0x00, 0xff
};
static char boe_ft8165_720p_video_on_cmd_214[] = {
	0x11, 0x00, 0x05, 0x80
};
static char boe_ft8165_720p_video_on_cmd_215[] = {
	0x29, 0x00, 0x05, 0x80
};
static char boe_ft8165_720p_video_on_cmd_216[] = {
	0x03, 0x00, 0x29, 0xc0, 0x51, 0x00, 0x00, 0xff
};
static char boe_ft8165_720p_video_on_cmd_217[] = {
	0x02, 0x00, 0x29, 0xc0, 0x53, 0x2c, 0xff, 0xff
};
static char boe_ft8165_720p_video_on_cmd_218[] = {
	0x02, 0x00, 0x29, 0xc0, 0x55, 0x00, 0xff, 0xff
};
static char boe_ft8165_720p_video_on_cmd_219[] = {
	0x02, 0x00, 0x29, 0xc0, 0x35, 0x00, 0xff, 0xff
};

static struct mipi_dsi_cmd boe_ft8165_720p_video_on_command[] = {
	{ sizeof(boe_ft8165_720p_video_on_cmd_0), boe_ft8165_720p_video_on_cmd_0, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_1), boe_ft8165_720p_video_on_cmd_1, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_2), boe_ft8165_720p_video_on_cmd_2, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_3), boe_ft8165_720p_video_on_cmd_3, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_4), boe_ft8165_720p_video_on_cmd_4, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_5), boe_ft8165_720p_video_on_cmd_5, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_6), boe_ft8165_720p_video_on_cmd_6, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_7), boe_ft8165_720p_video_on_cmd_7, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_8), boe_ft8165_720p_video_on_cmd_8, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_9), boe_ft8165_720p_video_on_cmd_9, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_10), boe_ft8165_720p_video_on_cmd_10, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_11), boe_ft8165_720p_video_on_cmd_11, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_12), boe_ft8165_720p_video_on_cmd_12, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_13), boe_ft8165_720p_video_on_cmd_13, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_14), boe_ft8165_720p_video_on_cmd_14, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_15), boe_ft8165_720p_video_on_cmd_15, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_16), boe_ft8165_720p_video_on_cmd_16, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_17), boe_ft8165_720p_video_on_cmd_17, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_18), boe_ft8165_720p_video_on_cmd_18, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_19), boe_ft8165_720p_video_on_cmd_19, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_20), boe_ft8165_720p_video_on_cmd_20, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_21), boe_ft8165_720p_video_on_cmd_21, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_22), boe_ft8165_720p_video_on_cmd_22, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_23), boe_ft8165_720p_video_on_cmd_23, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_24), boe_ft8165_720p_video_on_cmd_24, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_25), boe_ft8165_720p_video_on_cmd_25, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_26), boe_ft8165_720p_video_on_cmd_26, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_27), boe_ft8165_720p_video_on_cmd_27, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_28), boe_ft8165_720p_video_on_cmd_28, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_29), boe_ft8165_720p_video_on_cmd_29, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_30), boe_ft8165_720p_video_on_cmd_30, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_31), boe_ft8165_720p_video_on_cmd_31, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_32), boe_ft8165_720p_video_on_cmd_32, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_33), boe_ft8165_720p_video_on_cmd_33, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_34), boe_ft8165_720p_video_on_cmd_34, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_35), boe_ft8165_720p_video_on_cmd_35, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_36), boe_ft8165_720p_video_on_cmd_36, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_37), boe_ft8165_720p_video_on_cmd_37, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_38), boe_ft8165_720p_video_on_cmd_38, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_39), boe_ft8165_720p_video_on_cmd_39, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_40), boe_ft8165_720p_video_on_cmd_40, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_41), boe_ft8165_720p_video_on_cmd_41, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_42), boe_ft8165_720p_video_on_cmd_42, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_43), boe_ft8165_720p_video_on_cmd_43, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_44), boe_ft8165_720p_video_on_cmd_44, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_45), boe_ft8165_720p_video_on_cmd_45, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_46), boe_ft8165_720p_video_on_cmd_46, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_47), boe_ft8165_720p_video_on_cmd_47, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_48), boe_ft8165_720p_video_on_cmd_48, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_49), boe_ft8165_720p_video_on_cmd_49, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_50), boe_ft8165_720p_video_on_cmd_50, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_51), boe_ft8165_720p_video_on_cmd_51, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_52), boe_ft8165_720p_video_on_cmd_52, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_53), boe_ft8165_720p_video_on_cmd_53, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_54), boe_ft8165_720p_video_on_cmd_54, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_55), boe_ft8165_720p_video_on_cmd_55, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_56), boe_ft8165_720p_video_on_cmd_56, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_57), boe_ft8165_720p_video_on_cmd_57, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_58), boe_ft8165_720p_video_on_cmd_58, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_59), boe_ft8165_720p_video_on_cmd_59, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_60), boe_ft8165_720p_video_on_cmd_60, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_61), boe_ft8165_720p_video_on_cmd_61, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_62), boe_ft8165_720p_video_on_cmd_62, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_63), boe_ft8165_720p_video_on_cmd_63, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_64), boe_ft8165_720p_video_on_cmd_64, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_65), boe_ft8165_720p_video_on_cmd_65, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_66), boe_ft8165_720p_video_on_cmd_66, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_67), boe_ft8165_720p_video_on_cmd_67, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_68), boe_ft8165_720p_video_on_cmd_68, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_69), boe_ft8165_720p_video_on_cmd_69, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_70), boe_ft8165_720p_video_on_cmd_70, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_71), boe_ft8165_720p_video_on_cmd_71, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_72), boe_ft8165_720p_video_on_cmd_72, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_73), boe_ft8165_720p_video_on_cmd_73, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_74), boe_ft8165_720p_video_on_cmd_74, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_75), boe_ft8165_720p_video_on_cmd_75, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_76), boe_ft8165_720p_video_on_cmd_76, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_77), boe_ft8165_720p_video_on_cmd_77, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_78), boe_ft8165_720p_video_on_cmd_78, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_79), boe_ft8165_720p_video_on_cmd_79, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_80), boe_ft8165_720p_video_on_cmd_80, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_81), boe_ft8165_720p_video_on_cmd_81, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_82), boe_ft8165_720p_video_on_cmd_82, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_83), boe_ft8165_720p_video_on_cmd_83, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_84), boe_ft8165_720p_video_on_cmd_84, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_85), boe_ft8165_720p_video_on_cmd_85, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_86), boe_ft8165_720p_video_on_cmd_86, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_87), boe_ft8165_720p_video_on_cmd_87, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_88), boe_ft8165_720p_video_on_cmd_88, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_89), boe_ft8165_720p_video_on_cmd_89, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_90), boe_ft8165_720p_video_on_cmd_90, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_91), boe_ft8165_720p_video_on_cmd_91, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_92), boe_ft8165_720p_video_on_cmd_92, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_93), boe_ft8165_720p_video_on_cmd_93, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_94), boe_ft8165_720p_video_on_cmd_94, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_95), boe_ft8165_720p_video_on_cmd_95, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_96), boe_ft8165_720p_video_on_cmd_96, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_97), boe_ft8165_720p_video_on_cmd_97, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_98), boe_ft8165_720p_video_on_cmd_98, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_99), boe_ft8165_720p_video_on_cmd_99, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_100), boe_ft8165_720p_video_on_cmd_100, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_101), boe_ft8165_720p_video_on_cmd_101, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_102), boe_ft8165_720p_video_on_cmd_102, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_103), boe_ft8165_720p_video_on_cmd_103, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_104), boe_ft8165_720p_video_on_cmd_104, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_105), boe_ft8165_720p_video_on_cmd_105, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_106), boe_ft8165_720p_video_on_cmd_106, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_107), boe_ft8165_720p_video_on_cmd_107, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_108), boe_ft8165_720p_video_on_cmd_108, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_109), boe_ft8165_720p_video_on_cmd_109, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_110), boe_ft8165_720p_video_on_cmd_110, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_111), boe_ft8165_720p_video_on_cmd_111, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_112), boe_ft8165_720p_video_on_cmd_112, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_113), boe_ft8165_720p_video_on_cmd_113, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_114), boe_ft8165_720p_video_on_cmd_114, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_115), boe_ft8165_720p_video_on_cmd_115, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_116), boe_ft8165_720p_video_on_cmd_116, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_117), boe_ft8165_720p_video_on_cmd_117, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_118), boe_ft8165_720p_video_on_cmd_118, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_119), boe_ft8165_720p_video_on_cmd_119, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_120), boe_ft8165_720p_video_on_cmd_120, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_121), boe_ft8165_720p_video_on_cmd_121, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_122), boe_ft8165_720p_video_on_cmd_122, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_123), boe_ft8165_720p_video_on_cmd_123, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_124), boe_ft8165_720p_video_on_cmd_124, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_125), boe_ft8165_720p_video_on_cmd_125, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_126), boe_ft8165_720p_video_on_cmd_126, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_127), boe_ft8165_720p_video_on_cmd_127, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_128), boe_ft8165_720p_video_on_cmd_128, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_129), boe_ft8165_720p_video_on_cmd_129, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_130), boe_ft8165_720p_video_on_cmd_130, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_131), boe_ft8165_720p_video_on_cmd_131, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_132), boe_ft8165_720p_video_on_cmd_132, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_133), boe_ft8165_720p_video_on_cmd_133, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_134), boe_ft8165_720p_video_on_cmd_134, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_135), boe_ft8165_720p_video_on_cmd_135, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_136), boe_ft8165_720p_video_on_cmd_136, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_137), boe_ft8165_720p_video_on_cmd_137, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_138), boe_ft8165_720p_video_on_cmd_138, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_139), boe_ft8165_720p_video_on_cmd_139, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_140), boe_ft8165_720p_video_on_cmd_140, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_141), boe_ft8165_720p_video_on_cmd_141, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_142), boe_ft8165_720p_video_on_cmd_142, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_143), boe_ft8165_720p_video_on_cmd_143, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_144), boe_ft8165_720p_video_on_cmd_144, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_145), boe_ft8165_720p_video_on_cmd_145, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_146), boe_ft8165_720p_video_on_cmd_146, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_147), boe_ft8165_720p_video_on_cmd_147, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_148), boe_ft8165_720p_video_on_cmd_148, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_149), boe_ft8165_720p_video_on_cmd_149, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_150), boe_ft8165_720p_video_on_cmd_150, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_151), boe_ft8165_720p_video_on_cmd_151, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_152), boe_ft8165_720p_video_on_cmd_152, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_153), boe_ft8165_720p_video_on_cmd_153, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_154), boe_ft8165_720p_video_on_cmd_154, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_155), boe_ft8165_720p_video_on_cmd_155, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_156), boe_ft8165_720p_video_on_cmd_156, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_157), boe_ft8165_720p_video_on_cmd_157, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_158), boe_ft8165_720p_video_on_cmd_158, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_159), boe_ft8165_720p_video_on_cmd_159, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_160), boe_ft8165_720p_video_on_cmd_160, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_161), boe_ft8165_720p_video_on_cmd_161, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_162), boe_ft8165_720p_video_on_cmd_162, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_163), boe_ft8165_720p_video_on_cmd_163, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_164), boe_ft8165_720p_video_on_cmd_164, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_165), boe_ft8165_720p_video_on_cmd_165, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_166), boe_ft8165_720p_video_on_cmd_166, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_167), boe_ft8165_720p_video_on_cmd_167, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_168), boe_ft8165_720p_video_on_cmd_168, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_169), boe_ft8165_720p_video_on_cmd_169, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_170), boe_ft8165_720p_video_on_cmd_170, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_171), boe_ft8165_720p_video_on_cmd_171, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_172), boe_ft8165_720p_video_on_cmd_172, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_173), boe_ft8165_720p_video_on_cmd_173, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_174), boe_ft8165_720p_video_on_cmd_174, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_175), boe_ft8165_720p_video_on_cmd_175, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_176), boe_ft8165_720p_video_on_cmd_176, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_177), boe_ft8165_720p_video_on_cmd_177, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_178), boe_ft8165_720p_video_on_cmd_178, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_179), boe_ft8165_720p_video_on_cmd_179, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_180), boe_ft8165_720p_video_on_cmd_180, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_181), boe_ft8165_720p_video_on_cmd_181, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_182), boe_ft8165_720p_video_on_cmd_182, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_183), boe_ft8165_720p_video_on_cmd_183, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_184), boe_ft8165_720p_video_on_cmd_184, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_185), boe_ft8165_720p_video_on_cmd_185, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_186), boe_ft8165_720p_video_on_cmd_186, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_187), boe_ft8165_720p_video_on_cmd_187, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_188), boe_ft8165_720p_video_on_cmd_188, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_189), boe_ft8165_720p_video_on_cmd_189, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_190), boe_ft8165_720p_video_on_cmd_190, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_191), boe_ft8165_720p_video_on_cmd_191, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_192), boe_ft8165_720p_video_on_cmd_192, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_193), boe_ft8165_720p_video_on_cmd_193, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_194), boe_ft8165_720p_video_on_cmd_194, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_195), boe_ft8165_720p_video_on_cmd_195, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_196), boe_ft8165_720p_video_on_cmd_196, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_197), boe_ft8165_720p_video_on_cmd_197, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_198), boe_ft8165_720p_video_on_cmd_198, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_199), boe_ft8165_720p_video_on_cmd_199, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_200), boe_ft8165_720p_video_on_cmd_200, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_201), boe_ft8165_720p_video_on_cmd_201, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_202), boe_ft8165_720p_video_on_cmd_202, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_203), boe_ft8165_720p_video_on_cmd_203, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_204), boe_ft8165_720p_video_on_cmd_204, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_205), boe_ft8165_720p_video_on_cmd_205, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_206), boe_ft8165_720p_video_on_cmd_206, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_207), boe_ft8165_720p_video_on_cmd_207, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_208), boe_ft8165_720p_video_on_cmd_208, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_209), boe_ft8165_720p_video_on_cmd_209, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_210), boe_ft8165_720p_video_on_cmd_210, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_211), boe_ft8165_720p_video_on_cmd_211, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_212), boe_ft8165_720p_video_on_cmd_212, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_213), boe_ft8165_720p_video_on_cmd_213, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_214), boe_ft8165_720p_video_on_cmd_214, 90 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_215), boe_ft8165_720p_video_on_cmd_215, 5 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_216), boe_ft8165_720p_video_on_cmd_216, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_217), boe_ft8165_720p_video_on_cmd_217, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_218), boe_ft8165_720p_video_on_cmd_218, 0 },
	{ sizeof(boe_ft8165_720p_video_on_cmd_219), boe_ft8165_720p_video_on_cmd_219, 20 },
};

static char boe_ft8165_720p_video_off_cmd_0[] = {
	0x28, 0x00, 0x05, 0x80
};
static char boe_ft8165_720p_video_off_cmd_1[] = {
	0x10, 0x00, 0x05, 0x80
};
static char boe_ft8165_720p_video_off_cmd_2[] = {
	0x02, 0x00, 0x29, 0xc0, 0x00, 0x00, 0xff, 0xff
};
static char boe_ft8165_720p_video_off_cmd_3[] = {
	0x05, 0x00, 0x29, 0xc0, 0xf7, 0x5a, 0xa5, 0x95,
	0x27, 0xff, 0xff, 0xff
};
static char boe_ft8165_720p_video_off_cmd_4[] = {
	0x02, 0x00, 0x39, 0xc0, 0x00, 0x00, 0xff, 0xff
};
static char boe_ft8165_720p_video_off_cmd_5[] = {
	0x04, 0x00, 0x39, 0xc0, 0xff, 0x87, 0x19, 0x01
};
static char boe_ft8165_720p_video_off_cmd_6[] = {
	0x02, 0x00, 0x39, 0xc0, 0x00, 0x80, 0xff, 0xff
};
static char boe_ft8165_720p_video_off_cmd_7[] = {
	0x03, 0x00, 0x39, 0xc0, 0xff, 0x87, 0x19, 0xff
};
static char boe_ft8165_720p_video_off_cmd_8[] = {
	0x02, 0x00, 0x39, 0xc0, 0x00, 0x00, 0xff, 0xff
};
static char boe_ft8165_720p_video_off_cmd_9[] = {
	0x04, 0x00, 0x39, 0xc0, 0xff, 0x00, 0x00, 0x00
};

static struct mipi_dsi_cmd boe_ft8165_720p_video_off_command[] = {
	{ sizeof(boe_ft8165_720p_video_off_cmd_0), boe_ft8165_720p_video_off_cmd_0, 20 },
	{ sizeof(boe_ft8165_720p_video_off_cmd_1), boe_ft8165_720p_video_off_cmd_1, 200 },
	{ sizeof(boe_ft8165_720p_video_off_cmd_2), boe_ft8165_720p_video_off_cmd_2, 0 },
	{ sizeof(boe_ft8165_720p_video_off_cmd_3), boe_ft8165_720p_video_off_cmd_3, 0 },
	{ sizeof(boe_ft8165_720p_video_off_cmd_4), boe_ft8165_720p_video_off_cmd_4, 0 },
	{ sizeof(boe_ft8165_720p_video_off_cmd_5), boe_ft8165_720p_video_off_cmd_5, 0 },
	{ sizeof(boe_ft8165_720p_video_off_cmd_6), boe_ft8165_720p_video_off_cmd_6, 0 },
	{ sizeof(boe_ft8165_720p_video_off_cmd_7), boe_ft8165_720p_video_off_cmd_7, 0 },
	{ sizeof(boe_ft8165_720p_video_off_cmd_8), boe_ft8165_720p_video_off_cmd_8, 0 },
	{ sizeof(boe_ft8165_720p_video_off_cmd_9), boe_ft8165_720p_video_off_cmd_9, 0 },
};

static struct command_state boe_ft8165_720p_video_state = {
	.oncommand_state = 0,
	.offcommand_state = 0,
};

static struct commandpanel_info boe_ft8165_720p_video_command_panel = {
	/* Unused, this is a video mode panel */
};

static struct videopanel_info boe_ft8165_720p_video_video_panel = {
	.hsync_pulse = 1,
	.hfp_power_mode = 0,
	.hbp_power_mode = 0,
	.hsa_power_mode = 0,
	.bllp_eof_power_mode = 1,
	.bllp_power_mode = 1,
	.traffic_mode = 2,
	/* This is bllp_eof_power_mode and bllp_power_mode combined */
	.bllp_eof_power = 1 << 3 | 1 << 0,
};

static struct lane_configuration boe_ft8165_720p_video_lane_config = {
	.dsi_lanes = 3,
	.dsi_lanemap = 0,
	.lane0_state = 1,
	.lane1_state = 1,
	.lane2_state = 1,
	.lane3_state = 0,
	.force_clk_lane_hs = 0,
};

static const uint32_t boe_ft8165_720p_video_timings[] = {
	
};

static struct panel_timing boe_ft8165_720p_video_timing_info = {
	.tclk_post = 0x0f,
	.tclk_pre = 0x37,
};

static struct panel_reset_sequence boe_ft8165_720p_video_reset_seq = {
	.pin_state = { 1, 0, 1 },
	.sleep = { 5, 1, 12 },
	.pin_direction = 2,
};

static struct backlight boe_ft8165_720p_video_backlight = {
	.bl_interface_type = BL_DCS,
	.bl_min_level = 1,
	.bl_max_level = 4095,
};

static inline void panel_boe_ft8165_720p_video_select(struct panel_struct *panel,
						      struct msm_panel_info *pinfo,
						      struct mdss_dsi_phy_ctrl *phy_db)
{
	panel->paneldata = &boe_ft8165_720p_video_panel_data;
	panel->panelres = &boe_ft8165_720p_video_panel_res;
	panel->color = &boe_ft8165_720p_video_color;
	panel->videopanel = &boe_ft8165_720p_video_video_panel;
	panel->commandpanel = &boe_ft8165_720p_video_command_panel;
	panel->state = &boe_ft8165_720p_video_state;
	panel->laneconfig = &boe_ft8165_720p_video_lane_config;
	panel->paneltiminginfo = &boe_ft8165_720p_video_timing_info;
	panel->panelresetseq = &boe_ft8165_720p_video_reset_seq;
	panel->backlightinfo = &boe_ft8165_720p_video_backlight;
	pinfo->mipi.panel_on_cmds = boe_ft8165_720p_video_on_command;
	pinfo->mipi.panel_off_cmds = boe_ft8165_720p_video_off_command;
	pinfo->mipi.num_of_panel_on_cmds = ARRAY_SIZE(boe_ft8165_720p_video_on_command);
	pinfo->mipi.num_of_panel_off_cmds = ARRAY_SIZE(boe_ft8165_720p_video_off_command);
	memcpy(phy_db->timing, boe_ft8165_720p_video_timings, TIMING_SIZE);
	phy_db->regulator_mode = DSI_PHY_REGULATOR_DCDC_MODE;
}

#endif /* _PANEL_BOE_FT8165_720P_VIDEO_H_ */
