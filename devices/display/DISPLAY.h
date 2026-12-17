/*
 * DISPLAY.h - VPro (Odyssey) display FIFO, display modes and scanout
 *
 * Labels: established (read from the cited binary and function or
 * offset), inferred (reasoning given), unknown.
 * Release: IRIX 6.5.30m, IP30 (Octane2), V12.
 * Binaries: odyssey.a (kernel objects), usr/lib/X11/dyDDX/odyssey.so
 * (X server module, stripped; addresses are its virtual addresses and
 * file offsets).
 */
#ifndef DISPLAY_H
#define DISPLAY_H

#include <stdint.h>

/* ===================================================================
 * 1. Display FIFO words
 * ===================================================================
 * One 64-bit store to base + 0x400000 (BUZZ.h ODSY_DFIFO_PORT) per
 * update. The high 32 bits are a header, the low 32 bits the data:
 *
 *   63    60 59          46 45     32 31                    0
 *   +-------+--------------+---------+-----------------------+
 *   | TYPE  |   ADDRESS    |  COUNT  |         DATA          |
 *   +-------+--------------+---------+-----------------------+
 *
 * established: gf_OdsySetDisplayMode (odsy_retrace.o) builds the header
 * as ((0x2900 + id) << 14) | 0x70000001; odsy_mapcolor (odsy_tport.o)
 * as (index << 14) | 0x30000001. Both put the data in the low word.
 * inferred: bits 13:0 of the header are a word count (1 in every use
 * read) and bits 31:28 a target selector; the split between the two
 * fields is not tested by any other value.
 */
#define DFIFO_HDR(type, addr)      (((uint32_t)(type) << 28) | \
                                    ((uint32_t)(addr) << 14) | 1u)
#define DFIFO_TYPE_CMAP            3   /* established as used */
#define DFIFO_TYPE_DISPLAY         7   /* established as used */

/* The general header form is (type << 28) | (address << 14) | 1 with the
 * data in the low word. Constant colours are 12 bits a channel: the
 * kernel widens an 8-bit value by repeating its top nibble,
 * c12 = c8 << 4 | c8 >> 4 (software expectation, kernel code). The waits
 * poll +0x106c bits 6:0 every 5 microseconds for at most 50 ms. */
/* Colour map entry (type 3, ADDRESS = entry index): three 10-bit
 * channels, R in 29:20, G in 19:10, B in 9:0. The kernel widens 8-bit
 * input by repeating the top two bits: c10 = c8 << 2 | c8 >> 6.
 * established: odsy_mapcolor. The kernel waits for the display FIFO to
 * drain fully (level 0) before the write. */
#define CMAP_R_SHIFT               20
#define CMAP_G_SHIFT               10
#define CMAP_B_SHIFT               0
#define CMAP_CHAN_MASK             0x3ffu

/* Display-mode table (type 7, ADDRESS = 0x2900 + id): one mode word per
 * display id. Bit 30 of the caller's mode is a software buffer flag: the
 * kernel strips it before the write and instead toggles the id's bit in
 * a driver mask, writing the id's bit to base + 0x10c4 or base + 0x10cc.
 * Ids below 32 only take that path. established: gf_OdsySetDisplayMode.
 * The kernel's start-up writes ids 0-39: 32 main, 8 overlay (established).
 * inferred: 0x10c4/0x10cc select front/back buffer per id. The kernel
 * waits for the display FIFO level to fall to 15 or less first. */
#define DISPLAY_MODE_ADDR(id)      (0x2900 + (id))
#define DISPLAY_MODE_SWFLAG        0x40000000u /* stripped by the kernel */

/* ===================================================================
 * 2. Display-mode words
 * ===================================================================
 * The X module does not build mode words; it carries them as constants
 * in two tables of {id, class, mode} triples in .sdata:
 *   table A: file offset 0x218248, VA 0x01738248
 *   table B: file offset 0x218380, VA 0x01738380
 * Only the colour-map field (below) is changed at run time, by
 * odsyValidateMode and odsyChangeDIDCmap, which then pass the word to
 * the kernel with ioctl 1017. established.
 *
 *   id  class  A mode     B mode    24:13        12:9  8:4   3:0
 *    0    0    0x4b5f00   -         0x25a        0xf   0x10  0
 *    1    0    0x4b5f10   -         0x25a        0xf   0x11  0
 *    2    0    0x4b5f20   -         0x25a        0xf   0x12  0
 *    3    0    0x4b5f30   -         0x25a        0xf   0x13  0
 *    4    0    0x4b5100   -         0x25a        0x8   0x10  0
 *    5    0    0x4b5c00   -         0x25a        0xe   0x00  0
 *    6    0    0x4b4600   -         0x25a        0x3   0x00  0
 *    7    0    0x520e00   -         0x290        0x7   0x00  0
 *    8    1    0x4b59a6   -         0x25a        0xc   0x1a  6
 *    9    1    0x4b57a6   -         0x25a        0xb   0x1a  6
 *   10    1    0x5215a6   -         0x290        0xa   0x1a  6
 *   11    1    0x5213a6   -         0x290        0x9   0x1a  6
 *   12    1    0x600da6   -         0x300        0x6   0x1a  6
 *   13    1    0x521590   -         0x290        0xa   0x19  0
 *   14    0    0x4b5f01   -         0x25a        0xf   0x10  1
 *   15    0    0x521101   0x965101  0x290/4b2    0x8   0x10  1
 *   16    0    0x521c01   0x965c01  0x290/4b2    0xe   0x00  1
 *   17    0    0x520601   0x964601  0x290/4b2    0x3   0x00  1
 *   18    1    0x5219a7   0x9659a7  0x290/4b2    0xc   0x1a  7
 *   19    1    0x5217a7   0x9657a7  0x290/4b2    0xb   0x1a  7
 *   20    3    -          0x9655a6  0x4b2        0xa   0x1a  6
 *   21    3    -          0x9653a6  0x4b2        0x9   0x1a  6
 *   22    3    -          0xa40da6  0x520        0x6   0x1a  6
 *   23    2    -          0x964e00  0x4b2        0x7   0x00  0
 * (Table B repeats ids 0-14 of table A unchanged; ids 32-36 follow in
 * both with another layout: {0x3c00, 0xa1..0xc3}.) established.
 * Earlier releases: the X module's two tables of IRIX 6.5.8 and 6.5.14
 * (ids 0 to 31 compared word for word with 6.5.30m) differ only in the
 * group of ids 4, 14 and 15. 6.5.8 has group 19 (0x4b5130, 0x4b5f31,
 * 0x521131 and, in table B, 0x965131); 6.5.14 and 6.5.30m have 16 as
 * listed. No release sets a bit in 31:25. established (tables read in
 * full).
 *
 * Bits 8:4: colour-map group. odsyChangeDIDCmap rewrites bits 8:4 for
 * ids below 32 and bits 7:3 otherwise. Group 26 (0x1a) appears on every
 * class-1/3 mode. established. inferred: group 26 is the gamma map used
 * by TrueColor windows and 16-19 are colour-index maps.
 */
#define MODE_CMAP_SHIFT            4
#define MODE_CMAP_MASK             0x1f0u
#define MODE_CMAP_GAMMA            26
/*
 * Bits 12:9: display-format code, four bits. Values seen on the
 * RGB (group 25 and 26) modes:
 *   0xc -> 4 bits a channel (X visual TrueColor 12)
 *   0xb -> 5 bits a channel (TrueColor 15)
 *   0xa -> 8 bits a channel (TrueColor 24, DirectColor 24)
 *   0x9 -> 10 bits a channel (TrueColor 30, first set, ids 11, 21)
 *   0x6 -> 12 bits a channel (ids 12, 22; see below)
 * and on the colour-index modes 0xf and 0x8 (8-bit PseudoColor,
 * StaticColor) and 0xe, 0x3 and 0x7 (12-bit PseudoColor). established
 * as values (tables read in full); the mapping to widths is inferred
 * from the visual each id serves.
 * Binding: the X module's visual table odsyVisuals (VA 0x017345f8, 53
 * VisualRec entries of 36 bytes) and odsyVisualPrivs (VA 0x0172af08, 20
 * bytes each) give every visual's class, depth and masks; the first
 * word of each private record is a mode-table id. established (both
 * tables read in full). Where it points:
 *   TrueColor 12 (masks 0xf/0xf0/0xf00)        ids 8, 18
 *   TrueColor 15 (0x1f/0x3e0/0x7c00)            ids 9, 19
 *   TrueColor 24                                ids 10, 20
 *   DirectColor 24                              id 13 (group 0x19)
 *   TrueColor 30, first set                     ids 11, 21
 *   TrueColor 30, second set                    ids 12, 22
 *   PseudoColor 12 (4096 entries)               ids 5, 16, 6, 17, 7, 23
 *   PseudoColor 8, StaticColor 8                ids 0, 4, 14, 15
 * inferred that the private word is the mode-table id: every TrueColor
 * and DirectColor row lands on a mode with group 26 or 25 and the
 * single/double pair the table pairs, and no row lands elsewhere.
 * Code 0x6 is 12 bits: the second 30-bit set (visual entries 49 to 52)
 * carries the RGBA 12/12/12/12 capability lists, and its layout groups
 * (0x300, 0x520) give a colour field four 2-byte units wide (eight
 * bytes, four 16-bit lanes), where the 10-bit set (0x290, 0x4b2) has a
 * field two units wide (the 4-byte 10:10:10:2 pixel). inferred. An
 * earlier text read bits 11:9 with 6 as a second 10-bit layout; that
 * is withdrawn, because bit 12 belongs to the code (0x6 and 0xe differ
 * only there) and bits 24:13, not 23:12, are the layout.
 */
#define MODE_FMT_SHIFT             9
#define MODE_FMT_MASK              0x1e00u
#define MODE_FMT_RGB10             9  /* 0x9, inferred */
#define MODE_FMT_RGB8              10 /* 0xa, inferred */
#define MODE_FMT_RGB5              11 /* 0xb, inferred */
#define MODE_FMT_RGB4              12 /* 0xc, inferred */
#define MODE_FMT_RGB12             6  /* 0x6, inferred */
/* Bits 24:13: the colour's placement in the board pixel, four 3-bit
 * groups from the top: the window's pixel size in 8-byte units (1 is 8
 * bytes, 2 is 16), the colour field's size in 2-byte units, and the
 * byte offsets, in 2-byte units, of buffer 0's colour field and of
 * buffer 1's. Values: 0x25a (8 bytes, 1 unit, offsets 3 and 2), 0x290
 * (8 bytes, 2 units, 2 and 0), 0x300 (8 bytes, 4 units, 0 and 0),
 * 0x4b2 (16 bytes, 2 units, 6 and 2), 0x520 (16 bytes, 4 units, 4 and
 * 0). The grouping is inferred: it reproduces the field offsets the
 * GL library uses for each window format (devices/buzz/measured.md,
 * sections 8 and 9), and the kernel's mask 0xfe001fff clears exactly
 * bits 24:13 (established), which makes them one block. The 6.5.7
 * library names this field pixel_field_format, bits 12:9
 * pixel_display_format and bits 8:4 clut_base.
 * Bits 3:0: 6 on single-buffered TrueColor modes, 7 on the
 * double-buffered ones (ids 18-19, table B), 1 on ids 14-17, 0 on the
 * rest. established as values; meaning unknown (but see the next
 * comment). */
/*
 * The textport's mode word. Which bits the driver sets, from the 6.5.30
 * binary alone:
 * established (6.5.30 kernel, odsyInitDBE in odsy_init.o, 0x2e60 to
 * 0x2e88, with the first mask word from kernel/kernel.md): the same
 * routine builds the word as ((X & 0xfe001fff) | 0x4b5e00) & 0xfffffe00
 * with X a stack word it never stores to, and the overlay word as
 * Y & 0xffffff00. So the fields the routine assigns cover bits 24:0 of
 * the main-mode word and bits 7:0 of the overlay word; bits 31:25 of
 * the main-mode word and 31:8 of the overlay word are assigned by
 * nothing and keep whatever the stack held.
 * inferred (by comparing the constants): 0x4b5e00 is the id 0 word above
 * (0x4b5f00, 8-bit PseudoColor) with bit 8 clear, i.e. the first
 * colour-map group 0 instead of 16 (bits 8:4); so bits 24:9, which
 * the textport sets to the 8-bit colour-index pair, hold the layout
 * (24:13 = 0x25a) and the display format (12:9 = 0xf), and a TrueColor
 * word changes them to another pair. Bits 3:0 (6 on TrueColor,
 * 7 on the double-buffered ones, 1 and 0 on colour-index ones) would be
 * gamma compensation, true colour and stereo with one spare bit: that
 * assignment is inferred from the count of fields alone.
 * unknown: bits 31:25. The OpenBSD driver sets two of them (bits 31 and
 * 28 of 0x905215a6, the word it writes to all 32 entries) and no
 * IRIX 6.5.30 word has either set; no named field covers them, so
 * their effect is not given by any software read. The same holds for
 * 6.5.8 and 6.5.14: odsyInitDBE builds the word with the same masks
 * (0xfe001fff, 0x4b5e00, 0xfffffe00) from a stack word it never stores
 * to, and the display-mode request passes bits 31:25 through, so no
 * release assigns them. established (the word build and the header build
 * read in 6.5.8 and 6.5.14). */

/* ===================================================================
 * 3. Narrow TrueColor visuals: how pixels are stored and shown
 * ===================================================================
 * The X module's fill path (odsyDrawMonoPixels, VA 0x0156bf5c-0x0156c3f0)
 * turns a TrueColor pixel value p into a drawing colour two ways. For a
 * 12-bit pixel (fields p[3:0], p[7:4], p[11:8]):
 *   12-bit colour operands of register 0x021 (BUZZ.h):
 *       R = p[3:0] << 8, G = p[7:4] << 8, B = p[11:8] << 8, A = 0xf00
 *   8-bit vertex colour words after 0xc580cc08:
 *       R = p[3:0] << 4, G = p[7:4] << 4, B = p[11:8] << 4
 * For a 15-bit pixel (p[4:0], p[9:5], p[14:10]):
 *       R = p[4:0] << 7 ... , A = 0x800      (12-bit operands)
 *       R = p[4:0] << 3 ...                  (8-bit words)
 * established: odsyDrawMonoPixels, both paths, both depths.
 *
 * So X stores a narrow channel value v in the TOP N bits of the channel
 * with the low bits zero, never replicated.
 *
 * Every TrueColor mode, narrow or wide, uses colour-map group 26
 * (section 2). With one shared map, a 12-bit window's white (p = 0xfff,
 * stored 0xf0 a channel) would show at the level of 24-bit 0xf0 unless
 * scanout itself widens the top four bits. inferred: for format codes
 * 0xc and 0xb, scanout takes the top N bits of each stored channel
 * (N = 4, 5) and widens them to full range before the colour map,
 * which confirms the reading that bits 12:9 select the channel width
 * and scanout keeps the top N bits.
 *
 * Repeat or scale: the X module's own conversion from a window's pixel
 * values to displayed RGB, odsyReadConvertPixels,
 * switches on the visual's depth. For 12-bit TrueColor it widens each
 * nibble n to n << 4 | n (VA 0x015b3c70); for 15-bit to
 * c << 3 | c >> 2; for 12-bit PseudoColor it looks the index up in the
 * 10-bit colour map and keeps the top 8 bits. established.
 * inferred: scanout repeats the top bits (0xf -> 0xff), because the
 * server's model of what a narrow pixel looks like repeats them. For 4
 * bits repeating equals scaling by 255/15 exactly; for 5 bits it differs
 * from a rounded scale by 255/31 at c = 3, 7, 24 and 28 (repeat 24, 57,
 * 198, 231; scale 25, 58, 197, 230), which is the test that would tell
 * them apart on a board. On hardware: unknown.
 * Whether the board stores the low bits at all for a narrow window
 * (readback, blending and logic ops would see them): unknown.
 */

/* ===================================================================
 * 4. Video timing generator addresses (display FIFO type 3)
 * ===================================================================
 * established: odsyLoadTimingTable (odsy_brdmgr.o) writes these as
 * type-3 display FIFO words from the 320-byte timing structure; the
 * structure offset feeding each is in display/README.md. What each
 * register does on the board: unknown unless stated.
 */
#define VTG_LINE_TABLE         0x2000 /* up to 2048 16-bit entries, two
                                         per word, even entry low.
                                         Entry: bit 15 ends the line
                                         type; a timed entry holds a
                                         duration in pixel clocks in
                                         bits 14:8 and signal levels in
                                         bits 7:0; an event entry takes
                                         no time. Every line type of 34
                                         shipped timing files sums its
                                         timed entries to the pixels per
                                         line (inferred split, see
                                         display/README.md, "Which signal
                                         a line-table low-byte bit
                                         drives"). Signals are numbered
                                         0..20 as bits of the timing
                                         generator's enable and initial
                                         state words; bit 5 is the DAC
                                         blank, bit 6 is unused. */
#define VTG_FRAME_TABLE        0x2400 /* up to 256 entries: pairs of
                                         (line-table word index, count) */
#define VTG_CTRL0              0x2481 /* struct word 28 | 0x42 starts the
                                         generator (the last write of a
                                         mode set); an earlier write of 1
                                         holds it in reset (inferred) */
#define VTG_CTRL1              0x2482 /* struct word 32 */
#define VTG_CTRL2              0x2483 /* struct word 36 */
/* Not video timing: 0x2580 is the cursor position word and 0x2581 the
 * control word the cursor request rewrites (devices/display/README.md, cursor
 * section, pass 6; gf_OdsyPositionCursor, gfP_OdsyBRDMGRcursor).
 * established as the writers; the board meaning of 0x2581's bits is
 * unknown. Position data: (x - x0) << 16 | (y - y0) & 0xffff. */
#define CURSOR_POS             0x2580 /* type 3 or 7 by control bit 2 */
#define CURSOR_CTRL            0x2581 /* type 7, driver record -19664 */
#define CURSOR_IMAGE_A         0x2500 /* 128 words, established */
#define CURSOR_COLORS          0x2590 /* 15 words, established */
#define CURSOR_IMAGE_B         0x25c0 /* 64 words, established */
#define VTG_REG_2600           0x2600 /* struct word 164 */
#define VTG_REG_2680           0x2680 /* struct word 168 */
#define VTG_REG_26C0           0x26c0 /* struct word 160 */
#define VTG_MODE               0x2700 /* read-modify-write of board
                                         +0x233804: bits 14:12 and 17:15
                                         from struct words 212, 216; bit
                                         18 set once the clock settles */
#define VTG_REG_27C0(i)        (0x27c0 + (i)) /* i < 12: struct words
                                         40..84 */
#define VTG_REG_27CC           0x27cc /* struct word 88; 0 while the
                                         clock is reprogrammed */
#define VTG_GENLOCK_STATUS     0x27cd /* read only; odsyGenlockInterrupt
                                         tests bit 0 (valid) and bit 1
                                         (lost); see video-sync-hooks.md */
/* odsyConfigFb and odsyInitDBE also write 0x2802 and 0x2803 with 0.
 * The X module fills the two structure words from ActivePixelsPerLine
 * and FrameBufferHeight (established), and the 6.5.7 library calls the
 * two registers the scan-out width and height in pixels, so the names
 * below follow it. FrameBufferHeight equals ActiveLinesPerFrame in 69
 * of the 71 shipped formats (not in the two 1280x492 stereo ones). */
#define VTG_ACTIVE_PIXELS      0x2802 /* struct word 176, scan-out width */
#define VTG_ACTIVE_LINES       0x2803 /* struct word 180, scan-out
                                         height (FrameBufferHeight) */
/* 0x2804 to 0x2806 are mode flags, not a channel origin: the 6.5.7
 * library writes its interlace, dual-head and field-sequential mode
 * registers here, in this order, from the same format flags
 * (inferred from the order and the flag each is fed from). */
#define VTG_REG_2804           0x2804 /* struct word 200 bits 1:0:
                                         interlace mode */
#define VTG_REG_2805           0x2805 /* record second-channel flag,
                                         set from word 200 bit 4:
                                         dual-head mode */
#define VTG_REG_2806           0x2806 /* struct word 200 bit 5:
                                         field-sequential mode */
#define VTG_REG_2B00           0x2b00 /* struct word 208 bits 2:0 */

#endif /* DISPLAY_H */
