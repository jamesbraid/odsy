// @generated from devices/compositor/registers.toml by defs-gen - do not edit, change the source
// SPDX-License-Identifier: BSD-3-Clause
// defs-gen 5
// input sha256 30857c5f921b25f9ad9445691e093927a8b4372e3ae1770d6f0ea38b3c6370b8
// VPro (Odyssey) compositor chip: register numbers
#![allow(dead_code)]
#![allow(clippy::doc_markdown)]
#![cfg_attr(rustfmt, rustfmt_skip)]

pub const ATPG_FIRST_PIXEL: u32 = 0x5c; // established
pub const ATPG_OP_MODE: u32 = 0x5d; // established
pub const ATPG_RAMP: u32 = 0x5e; // established
pub const CRC_INPUT_0: u32 = 0x63; // established
pub const CRC_INPUT_1: u32 = 0x64; // established
pub const CRC_INPUT_2: u32 = 0x65; // established
pub const CRC_INPUT_3: u32 = 0x66; // established
pub const CRC_INPUT_CTRL: u32 = 0x5f; // established
pub const CRC_INPUT_STATUS: u32 = 0x60; // established
pub const CRC_OUTPUT: u32 = 0x67; // established
pub const CRC_OUTPUT_CTRL: u32 = 0x61; // established
pub const CRC_OUTPUT_STATUS: u32 = 0x62; // established
pub const DAC_CONFIG_DAC_CONFIG: u32 = 0x53; // established
pub const GAMMA_LOAD_CNT: u32 = 0x32; // established
pub const GAMMA_PROGRAM: u32 = 0x2d; // established
pub const GAMMA_READ_BLUE_LUT0: u32 = 0x3b; // established
pub const GAMMA_READ_BLUE_LUT1: u32 = 0x3c; // established
pub const GAMMA_READ_BLUE_LUT2: u32 = 0x3d; // established
pub const GAMMA_READ_BLUE_LUT3: u32 = 0x3e; // established
pub const GAMMA_READ_GREEN_LUT0: u32 = 0x37; // established
pub const GAMMA_READ_GREEN_LUT1: u32 = 0x38; // established
pub const GAMMA_READ_GREEN_LUT2: u32 = 0x39; // established
pub const GAMMA_READ_GREEN_LUT3: u32 = 0x3a; // established
pub const GAMMA_READ_RED_LUT0: u32 = 0x33; // established
pub const GAMMA_READ_RED_LUT1: u32 = 0x34; // established
pub const GAMMA_READ_RED_LUT2: u32 = 0x35; // established
pub const GAMMA_READ_RED_LUT3: u32 = 0x36; // established
pub const GAMMA_WRITE_ALL: u32 = 0x2e; // established
pub const GAMMA_WRITE_BLUE_LUT: u32 = 0x31; // established
pub const GAMMA_WRITE_GREEN_LUT: u32 = 0x30; // established
pub const GAMMA_WRITE_RED_LUT: u32 = 0x2f; // established
pub const I2C_CONTROL_LINK4: u32 = 0x55; // established
pub const I2C_CONTROL_LINK5: u32 = 0x56; // established
pub const I2C_PORT_ENUM: u32 = 0x57; // established
pub const I2C_STATUS_LINK4: u32 = 0x58; // established
pub const I2C_STATUS_LINK5: u32 = 0x59; // established
pub const NIC_0: u32 = 0x5a; // established
pub const NIC_1: u32 = 0x5b; // established
pub const PFD_CONTROL: u32 = 0x40; // established
pub const PFD_HI_PATTERN_HI: u32 = 0x42; // established
pub const PFD_HI_PATTERN_LO: u32 = 0x41; // established
pub const PFD_LO_PATTERN_HI: u32 = 0x44; // established
pub const PFD_LO_PATTERN_LO: u32 = 0x43; // established
pub const TILE_F0_X: u32 = 0x23; // established
pub const TILE_F0_Y: u32 = 0x27; // established
pub const TILE_F1_X: u32 = 0x24; // established
pub const TILE_F1_Y: u32 = 0x28; // established
pub const TILE_F2_X: u32 = 0x25; // established
pub const TILE_F2_Y: u32 = 0x29; // established
pub const TILE_F3_X: u32 = 0x26; // established
pub const TILE_F3_Y: u32 = 0x2a; // established
pub const TILE_TILE_SPARE0: u32 = 0x2b; // established
pub const TILE_TILE_SPARE1: u32 = 0x2c; // established
pub const VERTICAL_RESET_CONTROL: u32 = 0x50; // established
pub const VTC_ACT_VID_EDGE0: u32 = 0x10; // established
pub const VTC_ACT_VID_EDGE1: u32 = 0x11; // established
pub const VTC_CBLANK_EDGE0: u32 = 0xc; // established
pub const VTC_CBLANK_EDGE1: u32 = 0xd; // established
pub const VTC_CBLANK_EDGE2: u32 = 0xe; // established
pub const VTC_CBLANK_EDGE3: u32 = 0xf; // established
pub const VTC_CLK_CNT: u32 = 0x1; // established
pub const VTC_CSYNC_EDGE0: u32 = 0x5; // established
pub const VTC_CSYNC_EDGE1: u32 = 0x6; // established
pub const VTC_CSYNC_EDGE2: u32 = 0x7; // established
pub const VTC_CSYNC_EDGE3: u32 = 0x8; // established
pub const VTC_CSYNC_EDGE4: u32 = 0x9; // established
pub const VTC_CSYNC_EDGE5: u32 = 0xa; // established
pub const VTC_CSYNC_EDGE6: u32 = 0xb; // established
pub const VTC_FIELD_EDGE0: u32 = 0x16; // established
pub const VTC_GLOBAL_EDGE0: u32 = 0x1f; // established
pub const VTC_HMASK_EDGE0: u32 = 0x1b; // established
pub const VTC_HMASK_EDGE1: u32 = 0x1c; // established
pub const VTC_HSYNC_EDGE0: u32 = 0x14; // established
pub const VTC_HSYNC_EDGE1: u32 = 0x15; // established
pub const VTC_LINE_COUNT: u32 = 0x2; // established
pub const VTC_LINE_LENGTH: u32 = 0x4; // established
pub const VTC_LINE_TYPE: u32 = 0x3; // established
pub const VTC_PLLEN_EDGE0: u32 = 0x1d; // established
pub const VTC_PLLEN_EDGE1: u32 = 0x1e; // established
pub const VTC_SPARE5_EDGE0: u32 = 0x20; // established
pub const VTC_SPARE5_EDGE1: u32 = 0x21; // established
pub const VTC_SPARE5_EDGE2: u32 = 0x22; // established
pub const VTC_THSYNC_EDGE0: u32 = 0x19; // established
pub const VTC_THSYNC_EDGE1: u32 = 0x1a; // established
pub const VTC_VBLANK_EDGE0: u32 = 0x12; // established
pub const VTC_VBLANK_EDGE1: u32 = 0x13; // established
pub const VTC_VID_CNT: u32 = 0x0; // established
pub const VTC_VSYNC_EDGE0: u32 = 0x17; // established
pub const VTC_VSYNC_EDGE1: u32 = 0x18; // established
