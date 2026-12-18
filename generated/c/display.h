/* generated from devices/display/registers.toml by defs-gen - do not edit,
 * change the source */
/* SPDX-License-Identifier: BSD-3-Clause */
/* defs-gen 5 */
/* input sha256 8ac6543e28bbd71599a841c4505ead90eb9e8e0d178d65efbcdcf8f58d7559ff */
/* VPro (Odyssey) display registers (publish-safe subset) */
#ifndef DISPLAY_GEN_H
#define DISPLAY_GEN_H

#include <stdint.h>


/*
 * Colour map. One entry per register, indexed by the entry number in the
 * display FIFO header address. Each entry packs three 10-bit channels. The
 * software widens an 8-bit input channel c to 10 bits as (c << 2) | (c >>
 * 6), repeating the top two bits. The map has 8192 entries: the published
 * diagnostic reference steps the red, green and blue index to 8191 and
 * calls that the maximum size, and the line table begins where the map
 * ends. No X visual declares more than 4096 entries. Bits 31:30 are never
 * set by any shipped writer. The driver waits for the display FIFO to
 * drain before a textport write; the X server path loads runs of entries
 * as multi-word FIFO packets of the retrace-synchronised kind.
 */
/* cmap: w32, space display_regs, reset unknown; odsy binary analysis of the
 * shipped display driver */
#define DISPLAY_CMAP_OFFSET                          0x0u /* established */
#define DISPLAY_CMAP_COUNT                           8192
#define DISPLAY_CMAP_STRIDE                          1
#define DISPLAY_CMAP_TOP_SHIFT                       30 /* unknown */
#define DISPLAY_CMAP_TOP_MASK                        0x3u
#define DISPLAY_CMAP_TOP_INPLACE (DISPLAY_CMAP_TOP_MASK << DISPLAY_CMAP_TOP_SHIFT)
#define DISPLAY_CMAP_R_SHIFT                         20 /* established */
#define DISPLAY_CMAP_R_MASK                          0x3ffu
#define DISPLAY_CMAP_R_INPLACE (DISPLAY_CMAP_R_MASK << DISPLAY_CMAP_R_SHIFT)
#define DISPLAY_CMAP_G_SHIFT                         10 /* established */
#define DISPLAY_CMAP_G_MASK                          0x3ffu
#define DISPLAY_CMAP_G_INPLACE (DISPLAY_CMAP_G_MASK << DISPLAY_CMAP_G_SHIFT)
#define DISPLAY_CMAP_B_SHIFT                         0 /* established */
#define DISPLAY_CMAP_B_MASK                          0x3ffu
#define DISPLAY_CMAP_B_INPLACE (DISPLAY_CMAP_B_MASK << DISPLAY_CMAP_B_SHIFT)

/*
 * Video timing line table, up to 2048 16-bit entries, two per word with
 * the even entry in the low half. A line type is a run of entries ending
 * at the first entry with bit 15 set. Bits 14:8 of a timed entry are a
 * duration in pixel clocks; an entry that follows a timed entry whose
 * low-byte bit 7 is clear is an event and takes no time. With that rule
 * every line type of the 71 shipped formats sums to its line total. Bits
 * 6:0 of a timed entry's low byte are the levels of seven timing-generator
 * outputs (vertical interrupt, swap-ready lock, end of line, host-interface
 * vertical update, monitor blank, end of field, source request) and bit 7
 * is the event-follows flag; what an event entry does is unknown. The
 * loader zeroes the whole table (1024 words) before it sends a new one.
 */
/* line_table: w32, space display_regs, reset unknown; odsy binary analysis of
 * the shipped display driver */
#define DISPLAY_LINE_TABLE_OFFSET                    0x2000u /* established */
#define DISPLAY_LINE_TABLE_COUNT                     1024
#define DISPLAY_LINE_TABLE_STRIDE                    1
#define DISPLAY_LINE_TABLE_E1_END_SHIFT              31 /* established */
#define DISPLAY_LINE_TABLE_E1_END_MASK               0x1u
#define DISPLAY_LINE_TABLE_E1_END_INPLACE (DISPLAY_LINE_TABLE_E1_END_MASK << DISPLAY_LINE_TABLE_E1_END_SHIFT)
#define DISPLAY_LINE_TABLE_E1_DURATION_SHIFT         24 /* inferred */
#define DISPLAY_LINE_TABLE_E1_DURATION_MASK          0x7fu
#define DISPLAY_LINE_TABLE_E1_DURATION_INPLACE (DISPLAY_LINE_TABLE_E1_DURATION_MASK << DISPLAY_LINE_TABLE_E1_DURATION_SHIFT)
#define DISPLAY_LINE_TABLE_E1_LEVELS_SHIFT           16 /* inferred */
#define DISPLAY_LINE_TABLE_E1_LEVELS_MASK            0xffu
#define DISPLAY_LINE_TABLE_E1_LEVELS_INPLACE (DISPLAY_LINE_TABLE_E1_LEVELS_MASK << DISPLAY_LINE_TABLE_E1_LEVELS_SHIFT)
#define DISPLAY_LINE_TABLE_E0_END_SHIFT              15 /* established */
#define DISPLAY_LINE_TABLE_E0_END_MASK               0x1u
#define DISPLAY_LINE_TABLE_E0_END_INPLACE (DISPLAY_LINE_TABLE_E0_END_MASK << DISPLAY_LINE_TABLE_E0_END_SHIFT)
#define DISPLAY_LINE_TABLE_E0_DURATION_SHIFT         8 /* inferred */
#define DISPLAY_LINE_TABLE_E0_DURATION_MASK          0x7fu
#define DISPLAY_LINE_TABLE_E0_DURATION_INPLACE (DISPLAY_LINE_TABLE_E0_DURATION_MASK << DISPLAY_LINE_TABLE_E0_DURATION_SHIFT)
#define DISPLAY_LINE_TABLE_E0_LEVELS_SHIFT           0 /* inferred */
#define DISPLAY_LINE_TABLE_E0_LEVELS_MASK            0xffu
#define DISPLAY_LINE_TABLE_E0_LEVELS_INPLACE (DISPLAY_LINE_TABLE_E0_LEVELS_MASK << DISPLAY_LINE_TABLE_E0_LEVELS_SHIFT)

/*
 * Video timing frame table, up to 256 16-bit entries, two per word like
 * the line table. Entries come in pairs: the position of a line type in
 * the line table (in 32-bit words) and how many consecutive lines use it.
 * The list ends with a (0, 0) pair. The counts of a timing add up to its
 * total lines per frame. The loader zeroes 128 words before it sends a new
 * table.
 */
/* frame_table: w32, space display_regs, reset unknown; odsy binary analysis of
 * the shipped display driver */
#define DISPLAY_FRAME_TABLE_OFFSET                   0x2400u /* established */
#define DISPLAY_FRAME_TABLE_COUNT                    128
#define DISPLAY_FRAME_TABLE_STRIDE                   1
#define DISPLAY_FRAME_TABLE_REPEAT_SHIFT             16 /* inferred */
#define DISPLAY_FRAME_TABLE_REPEAT_MASK              0xffffu
#define DISPLAY_FRAME_TABLE_REPEAT_INPLACE (DISPLAY_FRAME_TABLE_REPEAT_MASK << DISPLAY_FRAME_TABLE_REPEAT_SHIFT)
#define DISPLAY_FRAME_TABLE_POSITION_SHIFT           0 /* inferred */
#define DISPLAY_FRAME_TABLE_POSITION_MASK            0xffffu
#define DISPLAY_FRAME_TABLE_POSITION_INPLACE (DISPLAY_FRAME_TABLE_POSITION_MASK << DISPLAY_FRAME_TABLE_POSITION_SHIFT)

/*
 * Video timing generator control word. The loader writes 1 after the
 * clock is programmed, which holds the generator in reset while the tables
 * load, then the timing structure's control word (with 0x42 ORed in for an
 * external-sync timing). The genlock handler clears and sets bit 1 here as
 * the lock state changes (set while locked, inferred from the handler's
 * two branches).
 */
/* vtg_ctl: w32, space display_regs, reset unknown; odsy binary analysis of the
 * shipped display driver */
#define DISPLAY_VTG_CTL_OFFSET                       0x2481u /* established */
#define DISPLAY_VTG_CTL_LOCKED_SHIFT                 1 /* inferred */
#define DISPLAY_VTG_CTL_LOCKED_MASK                  0x1u
#define DISPLAY_VTG_CTL_LOCKED_INPLACE (DISPLAY_VTG_CTL_LOCKED_MASK << DISPLAY_VTG_CTL_LOCKED_SHIFT)

/*
 * Timing generator initial-state word. The driver reads it back once at
 * start-up as its shadow and clears bit 5 of the shadow to blank the
 * screen. The loader writes the timing structure's initial-state word
 * here.
 */
/* vtg_init_state: rw32, space display_regs, reset unknown; odsy binary analysis
 * of the shipped display driver */
#define DISPLAY_VTG_INIT_STATE_OFFSET                0x2482u /* established */
#define DISPLAY_VTG_INIT_STATE_BLANK_GATE_SHIFT      5 /* established */
#define DISPLAY_VTG_INIT_STATE_BLANK_GATE_MASK       0x1u
#define DISPLAY_VTG_INIT_STATE_BLANK_GATE_INPLACE (DISPLAY_VTG_INIT_STATE_BLANK_GATE_MASK << DISPLAY_VTG_INIT_STATE_BLANK_GATE_SHIFT)

/*
 * Timing generator channel-enable word. Blanking clears the three bits of
 * mask 0x23 (bits 5, 1 and 0) in the driver's shadow of it and unblanking
 * sets them again; the timing load writes the structure's word with the
 * driver's own bit 5 kept. The names are ours: what each bit gates is
 * unknown.
 */
/* vtg_chan_en: rw32, space display_regs, reset unknown; odsy binary analysis of
 * the shipped display driver */
#define DISPLAY_VTG_CHAN_EN_OFFSET                   0x2483u /* established */
#define DISPLAY_VTG_CHAN_EN_BLANK_GATE_5_SHIFT       5 /* established */
#define DISPLAY_VTG_CHAN_EN_BLANK_GATE_5_MASK        0x1u
#define DISPLAY_VTG_CHAN_EN_BLANK_GATE_5_INPLACE (DISPLAY_VTG_CHAN_EN_BLANK_GATE_5_MASK << DISPLAY_VTG_CHAN_EN_BLANK_GATE_5_SHIFT)
#define DISPLAY_VTG_CHAN_EN_BLANK_GATE_1_SHIFT       1 /* established */
#define DISPLAY_VTG_CHAN_EN_BLANK_GATE_1_MASK        0x1u
#define DISPLAY_VTG_CHAN_EN_BLANK_GATE_1_INPLACE (DISPLAY_VTG_CHAN_EN_BLANK_GATE_1_MASK << DISPLAY_VTG_CHAN_EN_BLANK_GATE_1_SHIFT)
#define DISPLAY_VTG_CHAN_EN_BLANK_GATE_0_SHIFT       0 /* established */
#define DISPLAY_VTG_CHAN_EN_BLANK_GATE_0_MASK        0x1u
#define DISPLAY_VTG_CHAN_EN_BLANK_GATE_0_INPLACE (DISPLAY_VTG_CHAN_EN_BLANK_GATE_0_MASK << DISPLAY_VTG_CHAN_EN_BLANK_GATE_0_SHIFT)

/*
 * Cursor image block A, 128 words. A 32 by 32 cursor at 4 bits a pixel is
 * 512 bytes, which is this block. Each pixel indexes the cursor colour
 * table; index 15 has no entry and what it shows is unknown. Pixel i of a
 * row, from the left, is nibble i mod 8 of word i div 8, from bit 0; a
 * hex dump of the words looks mirrored. The shipped driver names this
 * block the glyph plane and block B the alpha plane.
 */
/* cursor_image_a: w32, space display_regs, reset unknown; odsy binary analysis
 * of the shipped display driver */
#define DISPLAY_CURSOR_IMAGE_A_OFFSET                0x2500u /* established */
#define DISPLAY_CURSOR_IMAGE_A_COUNT                 128
#define DISPLAY_CURSOR_IMAGE_A_STRIDE                1

/*
 * Cursor position word: the cursor x minus the hotspot x in the high half
 * and y minus the hotspot y in the low half (read as signed 16-bit values:
 * inferred). The kernel sends it as a
 * display-FIFO record of type 3 when bit 2 of the cursor control word is
 * clear and type 7 when it is set (display.md, cursor). Whether a type 7
 * update takes effect at once or at the next frame is unknown.
 */
/* cursor_pos: w32, space display_regs, reset unknown; odsy binary analysis of
 * the shipped display driver */
#define DISPLAY_CURSOR_POS_OFFSET                    0x2580u /* established */
#define DISPLAY_CURSOR_POS_X_SHIFT                   16 /* established */
#define DISPLAY_CURSOR_POS_X_MASK                    0xffffu
#define DISPLAY_CURSOR_POS_X_INPLACE (DISPLAY_CURSOR_POS_X_MASK << DISPLAY_CURSOR_POS_X_SHIFT)
#define DISPLAY_CURSOR_POS_Y_SHIFT                   0 /* established */
#define DISPLAY_CURSOR_POS_Y_MASK                    0xffffu
#define DISPLAY_CURSOR_POS_Y_INPLACE (DISPLAY_CURSOR_POS_Y_MASK << DISPLAY_CURSOR_POS_Y_SHIFT)

/*
 * Cursor control word, sent whole on every change. Start-up writes 0. The
 * firmware textport clears bits 4:2 and sets bits 1:0 (established).
 *
 * Software use per bit, from a reading of the shipped X server module and
 * the kernel's display driver. That reading was not repeated for this entry,
 * so the grades are the reading's own:
 * - Bit 0: set in the word that shows the cursor and clear in the word that
 *   hides it, in both the X module and the kernel (usage established; that
 *   it is the display enable is inferred).
 * - Bit 1: kept by software as a "shown" flag. Hardware meaning unknown.
 * - Bit 2: set only for the X module's built-in crosshair cursor, and then the
 *   kernel tags its position records with header bit 30 (usage established;
 *   that it selects a hardware crosshair is inferred).
 * - Bit 3: no shipped writer sets it and the kernel's timing load clears it
 *   (meaning unknown; field-sequential enable is a name guess).
 * - Bit 4: set when one X screen spans two display channels. Hardware meaning
 *   unknown.
 * - Bit 5: marks the cursor on the second display channel (meaning inferred).
 *   The kernel sets it when it positions the cursor.
 * - Bits 31:30: set by the firmware, never by the X module or the kernel.
 *   Hardware meaning unknown.
 *
 * Settled by reading the kernel's cursor replay code beside the X module
 * (display README, "Replay code"): every word the
 * software sends to the board has bit 1 clear (the kernel's own writes mask it
 * off, its request path forwards the X module's word, and the X module clears
 * it
 * before each send), and the only bit 1 the code sets is in its own mirror of
 * the word after a send. So bit 0 is the enable
 * (inferred) and bit 1 is set by the firmware textport alone (meaning unknown).
 */
/* cursor_ctl: w32, space display_regs, reset unknown; odsy binary analysis of
 * the shipped display driver */
#define DISPLAY_CURSOR_CTL_OFFSET                    0x2581u /* established */
#define DISPLAY_CURSOR_CTL_TOGGLE_SHIFT              5 /* unknown */
#define DISPLAY_CURSOR_CTL_TOGGLE_MASK               0x1u
#define DISPLAY_CURSOR_CTL_TOGGLE_INPLACE (DISPLAY_CURSOR_CTL_TOGGLE_MASK << DISPLAY_CURSOR_CTL_TOGGLE_SHIFT)
#define DISPLAY_CURSOR_CTL_DUAL_HEAD_SHIFT           4 /* unknown */
#define DISPLAY_CURSOR_CTL_DUAL_HEAD_MASK            0x1u
#define DISPLAY_CURSOR_CTL_DUAL_HEAD_INPLACE (DISPLAY_CURSOR_CTL_DUAL_HEAD_MASK << DISPLAY_CURSOR_CTL_DUAL_HEAD_SHIFT)
#define DISPLAY_CURSOR_CTL_FIELD_SEQ_SHIFT           3 /* unknown */
#define DISPLAY_CURSOR_CTL_FIELD_SEQ_MASK            0x1u
#define DISPLAY_CURSOR_CTL_FIELD_SEQ_INPLACE (DISPLAY_CURSOR_CTL_FIELD_SEQ_MASK << DISPLAY_CURSOR_CTL_FIELD_SEQ_SHIFT)
#define DISPLAY_CURSOR_CTL_CROSSHAIR_SHIFT           2 /* unknown */
#define DISPLAY_CURSOR_CTL_CROSSHAIR_MASK            0x1u
#define DISPLAY_CURSOR_CTL_CROSSHAIR_INPLACE (DISPLAY_CURSOR_CTL_CROSSHAIR_MASK << DISPLAY_CURSOR_CTL_CROSSHAIR_SHIFT)
#define DISPLAY_CURSOR_CTL_BIT1_SHIFT                1 /* unknown */
#define DISPLAY_CURSOR_CTL_BIT1_MASK                 0x1u
#define DISPLAY_CURSOR_CTL_BIT1_INPLACE (DISPLAY_CURSOR_CTL_BIT1_MASK << DISPLAY_CURSOR_CTL_BIT1_SHIFT)
#define DISPLAY_CURSOR_CTL_ENABLE_SHIFT              0 /* inferred */
#define DISPLAY_CURSOR_CTL_ENABLE_MASK               0x1u
#define DISPLAY_CURSOR_CTL_ENABLE_INPLACE (DISPLAY_CURSOR_CTL_ENABLE_MASK << DISPLAY_CURSOR_CTL_ENABLE_SHIFT)

/*
 * Cursor colour table, 15 words for pixel values 0 to 14, in the colour-
 * map entry format. Software shifts an 8-bit value into the top eight bits
 * of each 10-bit field, leaving the low two bits zero.
 */
/* cursor_colors: w32, space display_regs, reset unknown; odsy binary analysis
 * of the shipped display driver */
#define DISPLAY_CURSOR_COLORS_OFFSET                 0x2590u /* established */
#define DISPLAY_CURSOR_COLORS_COUNT                  15
#define DISPLAY_CURSOR_COLORS_STRIDE                 1
#define DISPLAY_CURSOR_COLORS_TOP_SHIFT              30 /* unknown */
#define DISPLAY_CURSOR_COLORS_TOP_MASK               0x3u
#define DISPLAY_CURSOR_COLORS_TOP_INPLACE (DISPLAY_CURSOR_COLORS_TOP_MASK << DISPLAY_CURSOR_COLORS_TOP_SHIFT)
#define DISPLAY_CURSOR_COLORS_R_SHIFT                20 /* established */
#define DISPLAY_CURSOR_COLORS_R_MASK                 0x3ffu
#define DISPLAY_CURSOR_COLORS_R_INPLACE (DISPLAY_CURSOR_COLORS_R_MASK << DISPLAY_CURSOR_COLORS_R_SHIFT)
#define DISPLAY_CURSOR_COLORS_G_SHIFT                10 /* established */
#define DISPLAY_CURSOR_COLORS_G_MASK                 0x3ffu
#define DISPLAY_CURSOR_COLORS_G_INPLACE (DISPLAY_CURSOR_COLORS_G_MASK << DISPLAY_CURSOR_COLORS_G_SHIFT)
#define DISPLAY_CURSOR_COLORS_B_SHIFT                0 /* established */
#define DISPLAY_CURSOR_COLORS_B_MASK                 0x3ffu
#define DISPLAY_CURSOR_COLORS_B_INPLACE (DISPLAY_CURSOR_COLORS_B_MASK << DISPLAY_CURSOR_COLORS_B_SHIFT)

/*
 * Cursor image block B, 64 words: 2 bits a pixel, the alpha plane that
 * decides where the cursor shows. Alpha 3 is an opaque cursor pixel and 0
 * transparent (inferred from the one shipped arrow image). Alpha 1 and 2
 * have no known fixed meaning.
 */
/* cursor_image_b: w32, space display_regs, reset unknown; odsy binary analysis
 * of the shipped display driver */
#define DISPLAY_CURSOR_IMAGE_B_OFFSET                0x25c0u /* established */
#define DISPLAY_CURSOR_IMAGE_B_COUNT                 64
#define DISPLAY_CURSOR_IMAGE_B_STRIDE                1

/*
 * Data-path control of the display chip. The timing load writes the
 * structure's word here and sets bit 7 when bit 6 of that word is set. The
 * blanking routine reads it back. The role is inferred from the order of
 * the driver's stores; bit meanings beyond the two named are unknown.
 */
/* datapath_ctl: rw32, space display_regs, reset unknown; odsy binary analysis
 * of the shipped display driver */
#define DISPLAY_DATAPATH_CTL_OFFSET                  0x2600u /* inferred */
#define DISPLAY_DATAPATH_CTL_BIT7_SHIFT              7 /* unknown */
#define DISPLAY_DATAPATH_CTL_BIT7_MASK               0x1u
#define DISPLAY_DATAPATH_CTL_BIT7_INPLACE (DISPLAY_DATAPATH_CTL_BIT7_MASK << DISPLAY_DATAPATH_CTL_BIT7_SHIFT)
#define DISPLAY_DATAPATH_CTL_BIT6_SHIFT              6 /* unknown */
#define DISPLAY_DATAPATH_CTL_BIT6_MASK               0x1u
#define DISPLAY_DATAPATH_CTL_BIT6_INPLACE (DISPLAY_DATAPATH_CTL_BIT6_MASK << DISPLAY_DATAPATH_CTL_BIT6_SHIFT)

/*
 * DAC test input word, three 10-bit channels. No driver writes it; the field
 * diagnostic's analog-output test writes it with a monitor attached, then
 * reads the three comparator bits of the DAC control register: a channel at
 * full scale reads 0 and a channel at zero reads 1, whatever the other two
 * carry. Reading as the DAC's input is inferred from that test.
 */
/* dac_data: w32, space display_regs, reset unknown; odsy binary analysis of the
 * shipped display driver */
#define DISPLAY_DAC_DATA_OFFSET                      0x2601u /* inferred */
#define DISPLAY_DAC_DATA_G_SHIFT                     22 /* inferred */
#define DISPLAY_DAC_DATA_G_MASK                      0x3ffu
#define DISPLAY_DAC_DATA_G_INPLACE (DISPLAY_DAC_DATA_G_MASK << DISPLAY_DAC_DATA_G_SHIFT)
#define DISPLAY_DAC_DATA_B_SHIFT                     12 /* inferred */
#define DISPLAY_DAC_DATA_B_MASK                      0x3ffu
#define DISPLAY_DAC_DATA_B_INPLACE (DISPLAY_DAC_DATA_B_MASK << DISPLAY_DAC_DATA_B_SHIFT)
#define DISPLAY_DAC_DATA_R_SHIFT                     2 /* inferred */
#define DISPLAY_DAC_DATA_R_MASK                      0x3ffu
#define DISPLAY_DAC_DATA_R_INPLACE (DISPLAY_DAC_DATA_R_MASK << DISPLAY_DAC_DATA_R_SHIFT)

/*
 * Written once per timing load from a word of the timing structure that
 * sits next to the DAC and data-path words. What it controls is unknown.
 */
/* aux_ctl: w32, space display_regs, reset unknown; odsy binary analysis of the
 * shipped display driver */
#define DISPLAY_AUX_CTL_OFFSET                       0x2680u /* established */

/*
 * DAC control. Blanking sets bit 0; the DAC-gain routine sets or clears
 * bit 1 with a read-modify-write; the timing load writes the structure's
 * DAC word. That bit 0 blanks is established by the routine; the polarity
 * of the gain bit is not known, so its name is inferred. Bits 6:4 are the
 * red, green and blue comparator outputs the field diagnostic reads (the
 * published diagnostic reference names them as the comparator bits of this
 * register).
 */
/* dac_ctl: rw32, space display_regs, reset unknown; odsy binary analysis of the
 * shipped display driver */
#define DISPLAY_DAC_CTL_OFFSET                       0x26c0u /* established */
#define DISPLAY_DAC_CTL_COMPARATOR_B_SHIFT           6 /* established */
#define DISPLAY_DAC_CTL_COMPARATOR_B_MASK            0x1u
#define DISPLAY_DAC_CTL_COMPARATOR_B_INPLACE (DISPLAY_DAC_CTL_COMPARATOR_B_MASK << DISPLAY_DAC_CTL_COMPARATOR_B_SHIFT)
#define DISPLAY_DAC_CTL_COMPARATOR_G_SHIFT           5 /* established */
#define DISPLAY_DAC_CTL_COMPARATOR_G_MASK            0x1u
#define DISPLAY_DAC_CTL_COMPARATOR_G_INPLACE (DISPLAY_DAC_CTL_COMPARATOR_G_MASK << DISPLAY_DAC_CTL_COMPARATOR_G_SHIFT)
#define DISPLAY_DAC_CTL_COMPARATOR_R_SHIFT           4 /* established */
#define DISPLAY_DAC_CTL_COMPARATOR_R_MASK            0x1u
#define DISPLAY_DAC_CTL_COMPARATOR_R_INPLACE (DISPLAY_DAC_CTL_COMPARATOR_R_MASK << DISPLAY_DAC_CTL_COMPARATOR_R_SHIFT)
#define DISPLAY_DAC_CTL_GAIN_SHIFT                   1 /* inferred */
#define DISPLAY_DAC_CTL_GAIN_MASK                    0x1u
#define DISPLAY_DAC_CTL_GAIN_INPLACE (DISPLAY_DAC_CTL_GAIN_MASK << DISPLAY_DAC_CTL_GAIN_SHIFT)
#define DISPLAY_DAC_CTL_BLANK_SHIFT                  0 /* established */
#define DISPLAY_DAC_CTL_BLANK_MASK                   0x1u
#define DISPLAY_DAC_CTL_BLANK_INPLACE (DISPLAY_DAC_CTL_BLANK_MASK << DISPLAY_DAC_CTL_BLANK_SHIFT)

/*
 * Genlock sync detector, first word. Written once per timing load from a word
 * of the timing structure; the packing is the one the shipped format compiler
 * uses, the roles are read from its variable names. Every shipped format has
 * bit 20:19 = 1, bit 0 = 0, and the pulse-skip byte at most 255.
 */
/* gen_sync_detect: w32, space display_regs, reset unknown; odsy binary analysis
 * of the shipped display driver */
#define DISPLAY_GEN_SYNC_DETECT_OFFSET               0x27c0u /* established */
#define DISPLAY_GEN_SYNC_DETECT_PULSE_SKIP_SHIFT     24 /* inferred */
#define DISPLAY_GEN_SYNC_DETECT_PULSE_SKIP_MASK      0xffu
#define DISPLAY_GEN_SYNC_DETECT_PULSE_SKIP_INPLACE (DISPLAY_GEN_SYNC_DETECT_PULSE_SKIP_MASK << DISPLAY_GEN_SYNC_DETECT_PULSE_SKIP_SHIFT)
#define DISPLAY_GEN_SYNC_DETECT_FIRST_PULSE_LEVEL_SHIFT 23 /* inferred */
#define DISPLAY_GEN_SYNC_DETECT_FIRST_PULSE_LEVEL_MASK 0x1u
#define DISPLAY_GEN_SYNC_DETECT_FIRST_PULSE_LEVEL_INPLACE (DISPLAY_GEN_SYNC_DETECT_FIRST_PULSE_LEVEL_MASK << DISPLAY_GEN_SYNC_DETECT_FIRST_PULSE_LEVEL_SHIFT)
#define DISPLAY_GEN_SYNC_DETECT_ENABLE_HIGH_PULSE_SHIFT 22 /* inferred */
#define DISPLAY_GEN_SYNC_DETECT_ENABLE_HIGH_PULSE_MASK 0x1u
#define DISPLAY_GEN_SYNC_DETECT_ENABLE_HIGH_PULSE_INPLACE (DISPLAY_GEN_SYNC_DETECT_ENABLE_HIGH_PULSE_MASK << DISPLAY_GEN_SYNC_DETECT_ENABLE_HIGH_PULSE_SHIFT)
#define DISPLAY_GEN_SYNC_DETECT_ENABLE_LOW_PULSE_SHIFT 21 /* inferred */
#define DISPLAY_GEN_SYNC_DETECT_ENABLE_LOW_PULSE_MASK 0x1u
#define DISPLAY_GEN_SYNC_DETECT_ENABLE_LOW_PULSE_INPLACE (DISPLAY_GEN_SYNC_DETECT_ENABLE_LOW_PULSE_MASK << DISPLAY_GEN_SYNC_DETECT_ENABLE_LOW_PULSE_SHIFT)
#define DISPLAY_GEN_SYNC_DETECT_SYNC_SOURCE_SHIFT    19 /* inferred */
#define DISPLAY_GEN_SYNC_DETECT_SYNC_SOURCE_MASK     0x3u
#define DISPLAY_GEN_SYNC_DETECT_SYNC_SOURCE_INPLACE (DISPLAY_GEN_SYNC_DETECT_SYNC_SOURCE_MASK << DISPLAY_GEN_SYNC_DETECT_SYNC_SOURCE_SHIFT)
#define DISPLAY_GEN_SYNC_DETECT_COMPARE_TOLERANCE_SHIFT 1 /* inferred */
#define DISPLAY_GEN_SYNC_DETECT_COMPARE_TOLERANCE_MASK 0x3ffffu
#define DISPLAY_GEN_SYNC_DETECT_COMPARE_TOLERANCE_INPLACE (DISPLAY_GEN_SYNC_DETECT_COMPARE_TOLERANCE_MASK << DISPLAY_GEN_SYNC_DETECT_COMPARE_TOLERANCE_SHIFT)
#define DISPLAY_GEN_SYNC_DETECT_FRAME_DETECT_SHIFT   0 /* inferred */
#define DISPLAY_GEN_SYNC_DETECT_FRAME_DETECT_MASK    0x1u
#define DISPLAY_GEN_SYNC_DETECT_FRAME_DETECT_INPLACE (DISPLAY_GEN_SYNC_DETECT_FRAME_DETECT_MASK << DISPLAY_GEN_SYNC_DETECT_FRAME_DETECT_SHIFT)

/*
 * Genlock detector level routing. Value 1 in every shipped format; the role is
 * inferred from the compiler's name.
 */
/* gen_sync_detect_level: w32, space display_regs, reset unknown; odsy binary
 * analysis of the shipped display driver */
#define DISPLAY_GEN_SYNC_DETECT_LEVEL_OFFSET         0x27c1u /* established */

/*
 * Genlock high-going sync pattern, low bits. The shipped value depends on
 * the format's scan type (one value for scan type 1, one for types 3 to 5,
 * two for two-field broadcast formats at 30 and 25 Hz); the values are in the
 * display notes.
 */
/* gen_pattern_hi_lo: w32, space display_regs, reset unknown; odsy binary
 * analysis of the shipped display driver */
#define DISPLAY_GEN_PATTERN_HI_LO_OFFSET             0x27c2u /* established */

/*
 * High bits of the high-going sync pattern: 0 except in the two-field broadcast
 * formats.
 */
/* gen_pattern_hi_hi: w32, space display_regs, reset unknown; odsy binary
 * analysis of the shipped display driver */
#define DISPLAY_GEN_PATTERN_HI_HI_OFFSET             0x27c3u /* established */

/*
 * Genlock low-going sync pattern, low bits; same scan-type grouping as the
 * high-going pattern, values in the display notes.
 */
/* gen_pattern_lo_lo: w32, space display_regs, reset unknown; odsy binary
 * analysis of the shipped display driver */
#define DISPLAY_GEN_PATTERN_LO_LO_OFFSET             0x27c4u /* established */

/*
 * High bits of the low-going sync pattern: 0 except in the two-field broadcast
 * formats.
 */
/* gen_pattern_lo_hi: w32, space display_regs, reset unknown; odsy binary
 * analysis of the shipped display driver */
#define DISPLAY_GEN_PATTERN_LO_HI_OFFSET             0x27c5u /* established */

/*
 * Genlock phase detector, first word: the frame period in display-bus clocks
 * in bits 23:0 and the low byte of the line count that gains lock in bits
 * 31:24. The line count is a percentage of the frame (40, 40, 25, 15 and 20
 * percent for scan types 1 to 5).
 */
/* gen_phase_lo: w32, space display_regs, reset unknown; odsy binary analysis of
 * the shipped display driver */
#define DISPLAY_GEN_PHASE_LO_OFFSET                  0x27c6u /* established */
#define DISPLAY_GEN_PHASE_LO_LINES_LOW_SHIFT         24 /* inferred */
#define DISPLAY_GEN_PHASE_LO_LINES_LOW_MASK          0xffu
#define DISPLAY_GEN_PHASE_LO_LINES_LOW_INPLACE (DISPLAY_GEN_PHASE_LO_LINES_LOW_MASK << DISPLAY_GEN_PHASE_LO_LINES_LOW_SHIFT)
#define DISPLAY_GEN_PHASE_LO_FRAME_PERIOD_SHIFT      0 /* inferred */
#define DISPLAY_GEN_PHASE_LO_FRAME_PERIOD_MASK       0xffffffu
#define DISPLAY_GEN_PHASE_LO_FRAME_PERIOD_INPLACE (DISPLAY_GEN_PHASE_LO_FRAME_PERIOD_MASK << DISPLAY_GEN_PHASE_LO_FRAME_PERIOD_SHIFT)

/*
 * Genlock phase detector, second word. Every shipped format sets enable,
 * loses lock after 6 frames and gains it after 3.
 */
/* gen_phase_hi: w32, space display_regs, reset unknown; odsy binary analysis of
 * the shipped display driver */
#define DISPLAY_GEN_PHASE_HI_OFFSET                  0x27c7u /* established */
#define DISPLAY_GEN_PHASE_HI_ENABLE_SHIFT            10 /* inferred */
#define DISPLAY_GEN_PHASE_HI_ENABLE_MASK             0x1u
#define DISPLAY_GEN_PHASE_HI_ENABLE_INPLACE (DISPLAY_GEN_PHASE_HI_ENABLE_MASK << DISPLAY_GEN_PHASE_HI_ENABLE_SHIFT)
#define DISPLAY_GEN_PHASE_HI_FRAMES_TO_LOSE_SHIFT    7 /* inferred */
#define DISPLAY_GEN_PHASE_HI_FRAMES_TO_LOSE_MASK     0x7u
#define DISPLAY_GEN_PHASE_HI_FRAMES_TO_LOSE_INPLACE (DISPLAY_GEN_PHASE_HI_FRAMES_TO_LOSE_MASK << DISPLAY_GEN_PHASE_HI_FRAMES_TO_LOSE_SHIFT)
#define DISPLAY_GEN_PHASE_HI_FRAMES_TO_GAIN_SHIFT    4 /* inferred */
#define DISPLAY_GEN_PHASE_HI_FRAMES_TO_GAIN_MASK     0x7u
#define DISPLAY_GEN_PHASE_HI_FRAMES_TO_GAIN_INPLACE (DISPLAY_GEN_PHASE_HI_FRAMES_TO_GAIN_MASK << DISPLAY_GEN_PHASE_HI_FRAMES_TO_GAIN_SHIFT)
#define DISPLAY_GEN_PHASE_HI_LINES_HIGH_SHIFT        0 /* inferred */
#define DISPLAY_GEN_PHASE_HI_LINES_HIGH_MASK         0xfu
#define DISPLAY_GEN_PHASE_HI_LINES_HIGH_INPLACE (DISPLAY_GEN_PHASE_HI_LINES_HIGH_MASK << DISPLAY_GEN_PHASE_HI_LINES_HIGH_SHIFT)

/*
 * Genlock horizontal mask, first word: start (low byte), divider (0 in every
 * shipped format), line length in display-bus clocks and the edge select.
 */
/* gen_hmask_lo: w32, space display_regs, reset unknown; odsy binary analysis of
 * the shipped display driver */
#define DISPLAY_GEN_HMASK_LO_OFFSET                  0x27c8u /* established */
#define DISPLAY_GEN_HMASK_LO_START_LOW_SHIFT         24 /* inferred */
#define DISPLAY_GEN_HMASK_LO_START_LOW_MASK          0xffu
#define DISPLAY_GEN_HMASK_LO_START_LOW_INPLACE (DISPLAY_GEN_HMASK_LO_START_LOW_MASK << DISPLAY_GEN_HMASK_LO_START_LOW_SHIFT)
#define DISPLAY_GEN_HMASK_LO_DIVIDER_SHIFT           16 /* inferred */
#define DISPLAY_GEN_HMASK_LO_DIVIDER_MASK            0xffu
#define DISPLAY_GEN_HMASK_LO_DIVIDER_INPLACE (DISPLAY_GEN_HMASK_LO_DIVIDER_MASK << DISPLAY_GEN_HMASK_LO_DIVIDER_SHIFT)
#define DISPLAY_GEN_HMASK_LO_LINE_LENGTH_SHIFT       1 /* inferred */
#define DISPLAY_GEN_HMASK_LO_LINE_LENGTH_MASK        0x7fffu
#define DISPLAY_GEN_HMASK_LO_LINE_LENGTH_INPLACE (DISPLAY_GEN_HMASK_LO_LINE_LENGTH_MASK << DISPLAY_GEN_HMASK_LO_LINE_LENGTH_SHIFT)
#define DISPLAY_GEN_HMASK_LO_EDGE_SHIFT              0 /* inferred */
#define DISPLAY_GEN_HMASK_LO_EDGE_MASK               0x1u
#define DISPLAY_GEN_HMASK_LO_EDGE_INPLACE (DISPLAY_GEN_HMASK_LO_EDGE_MASK << DISPLAY_GEN_HMASK_LO_EDGE_SHIFT)

/*
 * Genlock horizontal mask, second word: width (three horizontal sync times) and
 * the high bits of the start.
 */
/* gen_hmask_hi: w32, space display_regs, reset unknown; odsy binary analysis of
 * the shipped display driver */
#define DISPLAY_GEN_HMASK_HI_OFFSET                  0x27c9u /* established */
#define DISPLAY_GEN_HMASK_HI_WIDTH_SHIFT             7 /* inferred */
#define DISPLAY_GEN_HMASK_HI_WIDTH_MASK              0x7fffu
#define DISPLAY_GEN_HMASK_HI_WIDTH_INPLACE (DISPLAY_GEN_HMASK_HI_WIDTH_MASK << DISPLAY_GEN_HMASK_HI_WIDTH_SHIFT)
#define DISPLAY_GEN_HMASK_HI_START_HIGH_SHIFT        0 /* inferred */
#define DISPLAY_GEN_HMASK_HI_START_HIGH_MASK         0x7fu
#define DISPLAY_GEN_HMASK_HI_START_HIGH_INPLACE (DISPLAY_GEN_HMASK_HI_START_HIGH_MASK << DISPLAY_GEN_HMASK_HI_START_HIGH_SHIFT)

/*
 * Genlock back-porch clamp: delay of one horizontal sync time, width 0 and edge
 * 1 in every shipped format.
 */
/* gen_bp_clamp: w32, space display_regs, reset unknown; odsy binary analysis of
 * the shipped display driver */
#define DISPLAY_GEN_BP_CLAMP_OFFSET                  0x27cau /* established */
#define DISPLAY_GEN_BP_CLAMP_WIDTH_SHIFT             16 /* inferred */
#define DISPLAY_GEN_BP_CLAMP_WIDTH_MASK              0x3ffu
#define DISPLAY_GEN_BP_CLAMP_WIDTH_INPLACE (DISPLAY_GEN_BP_CLAMP_WIDTH_MASK << DISPLAY_GEN_BP_CLAMP_WIDTH_SHIFT)
#define DISPLAY_GEN_BP_CLAMP_DELAY_SHIFT             1 /* inferred */
#define DISPLAY_GEN_BP_CLAMP_DELAY_MASK              0x7fffu
#define DISPLAY_GEN_BP_CLAMP_DELAY_INPLACE (DISPLAY_GEN_BP_CLAMP_DELAY_MASK << DISPLAY_GEN_BP_CLAMP_DELAY_SHIFT)
#define DISPLAY_GEN_BP_CLAMP_EDGE_SHIFT              0 /* inferred */
#define DISPLAY_GEN_BP_CLAMP_EDGE_MASK               0x1u
#define DISPLAY_GEN_BP_CLAMP_EDGE_INPLACE (DISPLAY_GEN_BP_CLAMP_EDGE_MASK << DISPLAY_GEN_BP_CLAMP_EDGE_SHIFT)

/*
 * Genlock clocking and horizontal-rate divide; 0 in every shipped format.
 */
/* gen_clocking: w32, space display_regs, reset unknown; odsy binary analysis of
 * the shipped display driver */
#define DISPLAY_GEN_CLOCKING_OFFSET                  0x27cbu /* established */
#define DISPLAY_GEN_CLOCKING_HRATE_DIV_SHIFT         2 /* inferred */
#define DISPLAY_GEN_CLOCKING_HRATE_DIV_MASK          0x3fffffffu
#define DISPLAY_GEN_CLOCKING_HRATE_DIV_INPLACE (DISPLAY_GEN_CLOCKING_HRATE_DIV_MASK << DISPLAY_GEN_CLOCKING_HRATE_DIV_SHIFT)
#define DISPLAY_GEN_CLOCKING_CLOCKING_SHIFT          0 /* inferred */
#define DISPLAY_GEN_CLOCKING_CLOCKING_MASK           0x3u
#define DISPLAY_GEN_CLOCKING_CLOCKING_INPLACE (DISPLAY_GEN_CLOCKING_CLOCKING_MASK << DISPLAY_GEN_CLOCKING_CLOCKING_SHIFT)

/*
 * Genlock control. The timing load writes the structure's word here after
 * enabling the genlock interrupt source, and the genlock handler continues
 * only when bit 6 is set, which reads as a genlock-enabled flag (inferred).
 * While the clock is being reprogrammed
 * the word is held at 0.
 */
/* genlock_ctl: rw32, space display_regs, reset unknown; odsy binary analysis of
 * the shipped display driver */
#define DISPLAY_GENLOCK_CTL_OFFSET                   0x27ccu /* established */
#define DISPLAY_GENLOCK_CTL_TEST_SHIFT               7 /* inferred */
#define DISPLAY_GENLOCK_CTL_TEST_MASK                0x1u
#define DISPLAY_GENLOCK_CTL_TEST_INPLACE (DISPLAY_GENLOCK_CTL_TEST_MASK << DISPLAY_GENLOCK_CTL_TEST_SHIFT)
#define DISPLAY_GENLOCK_CTL_ENABLED_SHIFT            6 /* inferred */
#define DISPLAY_GENLOCK_CTL_ENABLED_MASK             0x1u
#define DISPLAY_GENLOCK_CTL_ENABLED_INPLACE (DISPLAY_GENLOCK_CTL_ENABLED_MASK << DISPLAY_GENLOCK_CTL_ENABLED_SHIFT)
#define DISPLAY_GENLOCK_CTL_SOURCE_SELECT_SHIFT      4 /* inferred */
#define DISPLAY_GENLOCK_CTL_SOURCE_SELECT_MASK       0x3u
#define DISPLAY_GENLOCK_CTL_SOURCE_SELECT_INPLACE (DISPLAY_GENLOCK_CTL_SOURCE_SELECT_MASK << DISPLAY_GENLOCK_CTL_SOURCE_SELECT_SHIFT)
#define DISPLAY_GENLOCK_CTL_MUX_B_SHIFT              2 /* inferred */
#define DISPLAY_GENLOCK_CTL_MUX_B_MASK               0x3u
#define DISPLAY_GENLOCK_CTL_MUX_B_INPLACE (DISPLAY_GENLOCK_CTL_MUX_B_MASK << DISPLAY_GENLOCK_CTL_MUX_B_SHIFT)
#define DISPLAY_GENLOCK_CTL_MUX_A_SHIFT              0 /* inferred */
#define DISPLAY_GENLOCK_CTL_MUX_A_MASK               0x3u
#define DISPLAY_GENLOCK_CTL_MUX_A_INPLACE (DISPLAY_GENLOCK_CTL_MUX_A_MASK << DISPLAY_GENLOCK_CTL_MUX_A_SHIFT)

/*
 * Genlock status, read only. The handler returns if bit 0 is clear. Bit 1
 * selects the branch that reprograms the clock part: set takes the "lost"
 * branch, clear the "got" one. The handler's own message calls bit 0 the
 * generator state; what bit 1 means beyond selecting the branch is unknown,
 * so the name valid is a guess.
 */
/* genlock_status: r32, space display_regs, reset unknown; odsy binary analysis
 * of the shipped display driver */
#define DISPLAY_GENLOCK_STATUS_OFFSET                0x27cdu /* inferred */
#define DISPLAY_GENLOCK_STATUS_LOST_SHIFT            1 /* inferred */
#define DISPLAY_GENLOCK_STATUS_LOST_MASK             0x1u
#define DISPLAY_GENLOCK_STATUS_LOST_INPLACE (DISPLAY_GENLOCK_STATUS_LOST_MASK << DISPLAY_GENLOCK_STATUS_LOST_SHIFT)
#define DISPLAY_GENLOCK_STATUS_VALID_SHIFT           0 /* inferred */
#define DISPLAY_GENLOCK_STATUS_VALID_MASK            0x1u
#define DISPLAY_GENLOCK_STATUS_VALID_INPLACE (DISPLAY_GENLOCK_STATUS_VALID_MASK << DISPLAY_GENLOCK_STATUS_VALID_SHIFT)

/*
 * Display-mode table: one mode word per display id. The kernel's start-up
 * writes 40 words, ids 0 to 39 (32 main, 8 overlay); the X module's tables
 * carry ids 0 to 23 and 32 to 36, and a guest program wrote id 37, so the
 * upper bound beyond 39 is unknown. Type-7 (retrace-
 * synchronised) FIFO writes. Ids below 32 are the window ids that double-
 * buffer; bit 30 of the caller's mode is a software buffer flag the kernel
 * strips before the write. For ids below 32 the colour-map group is bits
 * 8:4, for ids from 32 up it is bits 7:3, and bit 0 of an overlay-range word
 * reads as the overlay enable (inferred from the one guest
 * program that writes them, where it is set; no board read shows it). Bits 12:9
 * are a four-bit display
 * format: 0xc, 0xb, 0xa, 0x9 and 0x6 are RGB at 4, 5, 8, 10 and 12 bits a
 * channel, 0xf and 0x8 are 8-bit colour index and 0xe, 0x3 and 0x7 12-bit
 * colour index. The codes are established as values and their mapping to
 * width is inferred from which visual each table row serves. Bits 24:13
 * are four 3-bit groups placing the colour in the board pixel (inferred).
 * Colour-map
 * group 26 appears on every TrueColor mode and is read as the gamma map. A
 * published driver sets two bits among 31:25 (bits 31 and 28) in the one
 * word it writes to all entries; no shipped mode word has either set and
 * what they do is unknown.
 */
/* mode_table: w32, space display_regs, reset unknown; odsy binary analysis of
 * the shipped display driver */
#define DISPLAY_MODE_TABLE_OFFSET                    0x2900u /* established */
#define DISPLAY_MODE_TABLE_COUNT                     40
#define DISPLAY_MODE_TABLE_STRIDE                    1
#define DISPLAY_MODE_TABLE_TOP_SHIFT                 25 /* unknown */
#define DISPLAY_MODE_TABLE_TOP_MASK                  0x7fu
#define DISPLAY_MODE_TABLE_TOP_INPLACE (DISPLAY_MODE_TABLE_TOP_MASK << DISPLAY_MODE_TABLE_TOP_SHIFT)
#define DISPLAY_MODE_TABLE_LAYOUT_SHIFT              13 /* inferred */
#define DISPLAY_MODE_TABLE_LAYOUT_MASK               0xfffu
#define DISPLAY_MODE_TABLE_LAYOUT_INPLACE (DISPLAY_MODE_TABLE_LAYOUT_MASK << DISPLAY_MODE_TABLE_LAYOUT_SHIFT)
#define DISPLAY_MODE_TABLE_PIXEL_FORMAT_SHIFT        9 /* inferred */
#define DISPLAY_MODE_TABLE_PIXEL_FORMAT_MASK         0xfu
#define DISPLAY_MODE_TABLE_PIXEL_FORMAT_INPLACE (DISPLAY_MODE_TABLE_PIXEL_FORMAT_MASK << DISPLAY_MODE_TABLE_PIXEL_FORMAT_SHIFT)
#define DISPLAY_MODE_TABLE_PIXEL_FORMAT_CI12_B       3 /* inferred */
#define DISPLAY_MODE_TABLE_PIXEL_FORMAT_RGB12        6 /* inferred */
#define DISPLAY_MODE_TABLE_PIXEL_FORMAT_CI12_C       7 /* inferred */
#define DISPLAY_MODE_TABLE_PIXEL_FORMAT_CI8_B        8 /* inferred */
#define DISPLAY_MODE_TABLE_PIXEL_FORMAT_RGB10        9 /* inferred */
#define DISPLAY_MODE_TABLE_PIXEL_FORMAT_RGB8         10 /* inferred */
#define DISPLAY_MODE_TABLE_PIXEL_FORMAT_RGB5         11 /* inferred */
#define DISPLAY_MODE_TABLE_PIXEL_FORMAT_RGB4         12 /* inferred */
#define DISPLAY_MODE_TABLE_PIXEL_FORMAT_CI12_A       14 /* inferred */
#define DISPLAY_MODE_TABLE_PIXEL_FORMAT_CI8_A        15 /* inferred */
#define DISPLAY_MODE_TABLE_CMAP_GROUP_SHIFT          4 /* established */
#define DISPLAY_MODE_TABLE_CMAP_GROUP_MASK           0x1fu
#define DISPLAY_MODE_TABLE_CMAP_GROUP_INPLACE (DISPLAY_MODE_TABLE_CMAP_GROUP_MASK << DISPLAY_MODE_TABLE_CMAP_GROUP_SHIFT)
#define DISPLAY_MODE_TABLE_CMAP_GROUP_GAMMA          26 /* inferred */
#define DISPLAY_MODE_TABLE_LOW_CODE_SHIFT            0 /* unknown */
#define DISPLAY_MODE_TABLE_LOW_CODE_MASK             0xfu
#define DISPLAY_MODE_TABLE_LOW_CODE_INPLACE (DISPLAY_MODE_TABLE_LOW_CODE_MASK << DISPLAY_MODE_TABLE_LOW_CODE_SHIFT)

/*
 * Colour-map unit configuration. Start-up writes 0; the timing load stores
 * a flag bit of the timing load, the same flag it stores to the second
 * scan configuration register in generated/c/pbj.h.
 */
/* cmap_unit_ctl: w32, space display_regs, reset unknown; odsy binary analysis
 * of the shipped display driver */
#define DISPLAY_CMAP_UNIT_CTL_OFFSET                 0x2929u /* inferred */

/*
 * Red, green and blue overrides of the colour-map unit, in that order.
 * Start-up writes 0 to each.
 */
/* cmap_override: w32, space display_regs, reset unknown; odsy binary analysis
 * of the shipped display driver */
#define DISPLAY_CMAP_OVERRIDE_OFFSET                 0x292au /* inferred */
#define DISPLAY_CMAP_OVERRIDE_COUNT                  3
#define DISPLAY_CMAP_OVERRIDE_STRIDE                 1

/* hand-written helper macros */
#include "../../devices/display/helpers.h"

#endif /* DISPLAY_GEN_H */
