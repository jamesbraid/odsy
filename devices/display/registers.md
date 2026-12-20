<!-- generated from devices/display/registers.toml by defs-gen - do not edit, change the source -->
<!-- SPDX-License-Identifier: BSD-3-Clause -->
<!-- defs-gen 5 -->
<!-- input sha256 8ac6543e28bbd71599a841c4505ead90eb9e8e0d178d65efbcdcf8f58d7559ff -->

# VPro (Odyssey) display registers (publish-safe subset)

Display-half registers of the Odyssey board: colour map, line and frame tables, cursor, DAC, timing generator, genlock and the display-mode table.

Unit `display`, macro prefix `DISPLAY`.
Default source: odsy binary analysis of the shipped display driver.

Every item has a grade: established, observed, software expectation, inferred, approximation or unknown. A grade says how the item was derived from its source; it does not claim the item was measured on silicon.

## Address spaces

| Space | Offset unit | Description |
|---|---|---|
| display_regs | register index |  |

## Registers

| Register | Offset | Access | Width | Count | Space | Reset | Grade | Source |
|---|---|---|---|---|---|---|---|---|
| `cmap` | 0x0 | w | 32 | 8192 | display_regs | unknown | established | odsy binary analysis of the shipped display driver |
| `line_table` | 0x2000 | w | 32 | 1024 | display_regs | unknown | established | odsy binary analysis of the shipped display driver |
| `frame_table` | 0x2400 | w | 32 | 128 | display_regs | unknown | established | odsy binary analysis of the shipped display driver |
| `vtg_ctl` | 0x2481 | w | 32 |  | display_regs | unknown | established | odsy binary analysis of the shipped display driver |
| `vtg_init_state` | 0x2482 | rw | 32 |  | display_regs | unknown | established | odsy binary analysis of the shipped display driver |
| `vtg_chan_en` | 0x2483 | rw | 32 |  | display_regs | unknown | established | odsy binary analysis of the shipped display driver |
| `cursor_image_a` | 0x2500 | w | 32 | 128 | display_regs | unknown | established | odsy binary analysis of the shipped display driver |
| `cursor_pos` | 0x2580 | w | 32 |  | display_regs | unknown | established | odsy binary analysis of the shipped display driver |
| `cursor_ctl` | 0x2581 | w | 32 |  | display_regs | unknown | established | odsy binary analysis of the shipped display driver |
| `cursor_colors` | 0x2590 | w | 32 | 15 | display_regs | unknown | established | odsy binary analysis of the shipped display driver |
| `cursor_image_b` | 0x25c0 | w | 32 | 64 | display_regs | unknown | established | odsy binary analysis of the shipped display driver |
| `datapath_ctl` | 0x2600 | rw | 32 |  | display_regs | unknown | inferred | odsy binary analysis of the shipped display driver |
| `dac_data` | 0x2601 | w | 32 |  | display_regs | unknown | inferred | odsy binary analysis of the shipped display driver |
| `aux_ctl` | 0x2680 | w | 32 |  | display_regs | unknown | established | odsy binary analysis of the shipped display driver |
| `dac_ctl` | 0x26c0 | rw | 32 |  | display_regs | unknown | established | odsy binary analysis of the shipped display driver |
| `gen_sync_detect` | 0x27c0 | w | 32 |  | display_regs | unknown | established | odsy binary analysis of the shipped display driver |
| `gen_sync_detect_level` | 0x27c1 | w | 32 |  | display_regs | unknown | established | odsy binary analysis of the shipped display driver |
| `gen_pattern_hi_lo` | 0x27c2 | w | 32 |  | display_regs | unknown | established | odsy binary analysis of the shipped display driver |
| `gen_pattern_hi_hi` | 0x27c3 | w | 32 |  | display_regs | unknown | established | odsy binary analysis of the shipped display driver |
| `gen_pattern_lo_lo` | 0x27c4 | w | 32 |  | display_regs | unknown | established | odsy binary analysis of the shipped display driver |
| `gen_pattern_lo_hi` | 0x27c5 | w | 32 |  | display_regs | unknown | established | odsy binary analysis of the shipped display driver |
| `gen_phase_lo` | 0x27c6 | w | 32 |  | display_regs | unknown | established | odsy binary analysis of the shipped display driver |
| `gen_phase_hi` | 0x27c7 | w | 32 |  | display_regs | unknown | established | odsy binary analysis of the shipped display driver |
| `gen_hmask_lo` | 0x27c8 | w | 32 |  | display_regs | unknown | established | odsy binary analysis of the shipped display driver |
| `gen_hmask_hi` | 0x27c9 | w | 32 |  | display_regs | unknown | established | odsy binary analysis of the shipped display driver |
| `gen_bp_clamp` | 0x27ca | w | 32 |  | display_regs | unknown | established | odsy binary analysis of the shipped display driver |
| `gen_clocking` | 0x27cb | w | 32 |  | display_regs | unknown | established | odsy binary analysis of the shipped display driver |
| `genlock_ctl` | 0x27cc | rw | 32 |  | display_regs | unknown | established | odsy binary analysis of the shipped display driver |
| `genlock_status` | 0x27cd | r | 32 |  | display_regs | unknown | inferred | odsy binary analysis of the shipped display driver |
| `mode_table` | 0x2900 | w | 32 | 40 | display_regs | unknown | established | odsy binary analysis of the shipped display driver |
| `cmap_unit_ctl` | 0x2929 | w | 32 |  | display_regs | unknown | inferred | odsy binary analysis of the shipped display driver |
| `cmap_override` | 0x292a | w | 32 | 3 | display_regs | unknown | inferred | odsy binary analysis of the shipped display driver |

### Register `cmap`

Colour map. One entry per register, indexed by the entry number in the
display FIFO header address. Each entry packs three 10-bit channels. The
software widens an 8-bit input channel c to 10 bits as (c << 2) | (c >>
6), repeating the top two bits. The map has 8192 entries: the published
diagnostic reference steps the red, green and blue index to 8191 and
calls that the maximum size, and the line table begins where the map
ends. No X visual declares more than 4096 entries. Bits 31:30 are never
set by any shipped writer. The driver waits for the display FIFO to
drain before a textport write; the X server path loads runs of entries
as multi-word FIFO packets of the retrace-synchronised kind.

Array of 8192 registers, stride 1.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:30 | `top` | unknown |  | odsy binary analysis of the shipped display driver |  |
| 29:20 | `r` | established |  | odsy binary analysis of the shipped display driver |  |
| 19:10 | `g` | established |  | odsy binary analysis of the shipped display driver |  |
| 9:0 | `b` | established |  | odsy binary analysis of the shipped display driver |  |

### Register `line_table`

Video timing line table, up to 2048 16-bit entries, two per word with
the even entry in the low half. A line type is a run of entries ending
at the first entry with bit 15 set. Bits 14:8 of a timed entry are a
duration in pixel clocks; an entry that follows a timed entry whose
low-byte bit 7 is clear is an event and takes no time. With that rule
every line type of the 71 shipped formats sums to its line total. Bits
6:0 of a timed entry's low byte are the levels of seven timing-generator
outputs (vertical interrupt, swap-ready lock, end of line, host-interface
vertical update, monitor blank, end of field, source request) and bit 7
is the event-follows flag; what an event entry does is unknown. The
loader zeroes the whole table (1024 words) before it sends a new one.

Array of 1024 registers, stride 1.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31 | `e1_end` | established |  | odsy binary analysis of the shipped display driver |  |
| 30:24 | `e1_duration` | inferred |  | odsy binary analysis of the shipped display driver |  |
| 23:16 | `e1_levels` | inferred |  | odsy binary analysis of the shipped display driver |  |
| 15 | `e0_end` | established |  | odsy binary analysis of the shipped display driver |  |
| 14:8 | `e0_duration` | inferred |  | odsy binary analysis of the shipped display driver |  |
| 7:0 | `e0_levels` | inferred |  | odsy binary analysis of the shipped display driver |  |

### Register `frame_table`

Video timing frame table, up to 256 16-bit entries, two per word like
the line table. Entries come in pairs: the position of a line type in
the line table (in 32-bit words) and how many consecutive lines use it.
The list ends with a (0, 0) pair. The counts of a timing add up to its
total lines per frame. The loader zeroes 128 words before it sends a new
table.

Array of 128 registers, stride 1.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:16 | `repeat` | inferred |  | odsy binary analysis of the shipped display driver |  |
| 15:0 | `position` | inferred |  | odsy binary analysis of the shipped display driver |  |

### Register `vtg_ctl`

Video timing generator control word. The loader writes 1 after the
clock is programmed, which holds the generator in reset while the tables
load, then the timing structure's control word (with 0x42 ORed in for an
external-sync timing). The genlock handler clears and sets bit 1 here as
the lock state changes (set while locked, inferred from the handler's
two branches).

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 1 | `locked` | inferred |  | odsy binary analysis of the shipped display driver |  |

### Register `vtg_init_state`

Timing generator initial-state word. The driver reads it back once at
start-up as its shadow and clears bit 5 of the shadow to blank the
screen. The loader writes the timing structure's initial-state word
here.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 5 | `blank_gate` | established |  | odsy binary analysis of the shipped display driver |  |

### Register `vtg_chan_en`

Timing generator channel-enable word. Blanking clears the three bits of
mask 0x23 (bits 5, 1 and 0) in the driver's shadow of it and unblanking
sets them again; the timing load writes the structure's word with the
driver's own bit 5 kept. The names are ours: what each bit gates is
unknown.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 5 | `blank_gate_5` | established |  | odsy binary analysis of the shipped display driver |  |
| 1 | `blank_gate_1` | established |  | odsy binary analysis of the shipped display driver |  |
| 0 | `blank_gate_0` | established |  | odsy binary analysis of the shipped display driver |  |

### Register `cursor_image_a`

Cursor image block A, 128 words. A 32 by 32 cursor at 4 bits a pixel is
512 bytes, which is this block. Each pixel indexes the cursor colour
table; index 15 has no entry and what it shows is unknown. Pixel i of a
row, from the left, is nibble i mod 8 of word i div 8, from bit 0; a
hex dump of the words looks mirrored. The shipped driver names this
block the glyph plane and block B the alpha plane.

Array of 128 registers, stride 1.

### Register `cursor_pos`

Cursor position word: the cursor x minus the hotspot x in the high half
and y minus the hotspot y in the low half (read as signed 16-bit values:
inferred). The kernel sends it as a
display-FIFO record of type 3 when bit 2 of the cursor control word is
clear and type 7 when it is set (display.md, cursor). Whether a type 7
update takes effect at once or at the next frame is unknown.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:16 | `x` | established |  | odsy binary analysis of the shipped display driver |  |
| 15:0 | `y` | established |  | odsy binary analysis of the shipped display driver |  |

### Register `cursor_ctl`

Cursor control word, sent whole on every change. Start-up writes 0. The
firmware textport clears bits 4:2 and sets bits 1:0 (established).

Software use per bit, from a reading of the shipped X server module and
the kernel's display driver. That reading was not repeated for this entry,
so the grades are the reading's own:
- Bit 0: set in the word that shows the cursor and clear in the word that
  hides it, in both the X module and the kernel (usage established; that
  it is the display enable is inferred).
- Bit 1: kept by software as a "shown" flag. Hardware meaning unknown.
- Bit 2: set only for the X module's built-in crosshair cursor, and then the
  kernel tags its position records with header bit 30 (usage established;
  that it selects a hardware crosshair is inferred).
- Bit 3: no shipped writer sets it and the kernel's timing load clears it
  (meaning unknown; field-sequential enable is a name guess).
- Bit 4: set when one X screen spans two display channels. Hardware meaning
  unknown.
- Bit 5: marks the cursor on the second display channel (meaning inferred).
  The kernel sets it when it positions the cursor.
- Bits 31:30: set by the firmware, never by the X module or the kernel.
  Hardware meaning unknown.

Settled by reading the kernel's cursor replay code beside the X module
(display README, "Replay code"): every word the
software sends to the board has bit 1 clear (the kernel's own writes mask it
off, its request path forwards the X module's word, and the X module clears it
before each send), and the only bit 1 the code sets is in its own mirror of
the word after a send. So bit 0 is the enable
(inferred) and bit 1 is set by the firmware textport alone (meaning unknown).

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 5 | `toggle` | unknown |  | odsy binary analysis of the shipped display driver |  |
| 4 | `dual_head` | unknown |  | odsy binary analysis of the shipped display driver |  |
| 3 | `field_seq` | unknown |  | odsy binary analysis of the shipped display driver |  |
| 2 | `crosshair` | unknown |  | odsy binary analysis of the shipped display driver |  |
| 1 | `bit1` | unknown |  | odsy binary analysis of the shipped display driver |  |
| 0 | `enable` | inferred |  | odsy binary analysis of the shipped display driver |  |

### Register `cursor_colors`

Cursor colour table, 15 words for pixel values 0 to 14, in the colour-
map entry format. Software shifts an 8-bit value into the top eight bits
of each 10-bit field, leaving the low two bits zero.

Array of 15 registers, stride 1.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:30 | `top` | unknown |  | odsy binary analysis of the shipped display driver |  |
| 29:20 | `r` | established |  | odsy binary analysis of the shipped display driver |  |
| 19:10 | `g` | established |  | odsy binary analysis of the shipped display driver |  |
| 9:0 | `b` | established |  | odsy binary analysis of the shipped display driver |  |

### Register `cursor_image_b`

Cursor image block B, 64 words: 2 bits a pixel, the alpha plane that
decides where the cursor shows. Alpha 3 is an opaque cursor pixel and 0
transparent (inferred from the one shipped arrow image). Alpha 1 and 2
have no known fixed meaning.

Array of 64 registers, stride 1.

### Register `datapath_ctl`

Data-path control of the display chip. The timing load writes the
structure's word here and sets bit 7 when bit 6 of that word is set. The
blanking routine reads it back. The role is inferred from the order of
the driver's stores; bit meanings beyond the two named are unknown.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7 | `bit7` | unknown |  | odsy binary analysis of the shipped display driver |  |
| 6 | `bit6` | unknown |  | odsy binary analysis of the shipped display driver |  |

### Register `dac_data`

DAC test input word, three 10-bit channels. No driver writes it; the field
diagnostic's analog-output test writes it with a monitor attached, then
reads the three comparator bits of the DAC control register: a channel at
full scale reads 0 and a channel at zero reads 1, whatever the other two
carry. Reading as the DAC's input is inferred from that test.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:22 | `g` | inferred |  | odsy binary analysis of the shipped display driver |  |
| 21:12 | `b` | inferred |  | odsy binary analysis of the shipped display driver |  |
| 11:2 | `r` | inferred |  | odsy binary analysis of the shipped display driver |  |

### Register `aux_ctl`

Written once per timing load from a word of the timing structure that
sits next to the DAC and data-path words. What it controls is unknown.

### Register `dac_ctl`

DAC control. Blanking sets bit 0; the DAC-gain routine sets or clears
bit 1 with a read-modify-write; the timing load writes the structure's
DAC word. That bit 0 blanks is established by the routine; the polarity
of the gain bit is not known, so its name is inferred. Bits 6:4 are the
red, green and blue comparator outputs the field diagnostic reads (the
published diagnostic reference names them as the comparator bits of this
register).

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 6 | `comparator_b` | established |  | odsy binary analysis of the shipped display driver |  |
| 5 | `comparator_g` | established |  | odsy binary analysis of the shipped display driver |  |
| 4 | `comparator_r` | established |  | odsy binary analysis of the shipped display driver |  |
| 1 | `gain` | inferred |  | odsy binary analysis of the shipped display driver |  |
| 0 | `blank` | established |  | odsy binary analysis of the shipped display driver |  |

### Register `gen_sync_detect`

Genlock sync detector, first word. Written once per timing load from a word
of the timing structure; the packing is the one the shipped format compiler
uses, the roles are read from its variable names. Every shipped format has
bit 20:19 = 1, bit 0 = 0, and the pulse-skip byte at most 255.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:24 | `pulse_skip` | inferred |  | odsy binary analysis of the shipped display driver |  |
| 23 | `first_pulse_level` | inferred |  | odsy binary analysis of the shipped display driver |  |
| 22 | `enable_high_pulse` | inferred |  | odsy binary analysis of the shipped display driver |  |
| 21 | `enable_low_pulse` | inferred |  | odsy binary analysis of the shipped display driver |  |
| 20:19 | `sync_source` | inferred |  | odsy binary analysis of the shipped display driver |  |
| 18:1 | `compare_tolerance` | inferred |  | odsy binary analysis of the shipped display driver |  |
| 0 | `frame_detect` | inferred |  | odsy binary analysis of the shipped display driver |  |

### Register `gen_sync_detect_level`

Genlock detector level routing. Value 1 in every shipped format; the role is inferred from the compiler's name.

### Register `gen_pattern_hi_lo`

Genlock high-going sync pattern, low bits. The shipped value depends on
the format's scan type (one value for scan type 1, one for types 3 to 5,
two for two-field broadcast formats at 30 and 25 Hz); the values are in the
display notes.

### Register `gen_pattern_hi_hi`

High bits of the high-going sync pattern: 0 except in the two-field broadcast formats.

### Register `gen_pattern_lo_lo`

Genlock low-going sync pattern, low bits; same scan-type grouping as the
high-going pattern, values in the display notes.

### Register `gen_pattern_lo_hi`

High bits of the low-going sync pattern: 0 except in the two-field broadcast formats.

### Register `gen_phase_lo`

Genlock phase detector, first word: the frame period in display-bus clocks
in bits 23:0 and the low byte of the line count that gains lock in bits
31:24. The line count is a percentage of the frame (40, 40, 25, 15 and 20
percent for scan types 1 to 5).

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:24 | `lines_low` | inferred |  | odsy binary analysis of the shipped display driver |  |
| 23:0 | `frame_period` | inferred |  | odsy binary analysis of the shipped display driver |  |

### Register `gen_phase_hi`

Genlock phase detector, second word. Every shipped format sets enable,
loses lock after 6 frames and gains it after 3.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 10 | `enable` | inferred |  | odsy binary analysis of the shipped display driver |  |
| 9:7 | `frames_to_lose` | inferred |  | odsy binary analysis of the shipped display driver |  |
| 6:4 | `frames_to_gain` | inferred |  | odsy binary analysis of the shipped display driver |  |
| 3:0 | `lines_high` | inferred |  | odsy binary analysis of the shipped display driver |  |

### Register `gen_hmask_lo`

Genlock horizontal mask, first word: start (low byte), divider (0 in every
shipped format), line length in display-bus clocks and the edge select.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:24 | `start_low` | inferred |  | odsy binary analysis of the shipped display driver |  |
| 23:16 | `divider` | inferred |  | odsy binary analysis of the shipped display driver |  |
| 15:1 | `line_length` | inferred |  | odsy binary analysis of the shipped display driver |  |
| 0 | `edge` | inferred |  | odsy binary analysis of the shipped display driver |  |

### Register `gen_hmask_hi`

Genlock horizontal mask, second word: width (three horizontal sync times) and the high bits of the start.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 21:7 | `width` | inferred |  | odsy binary analysis of the shipped display driver |  |
| 6:0 | `start_high` | inferred |  | odsy binary analysis of the shipped display driver |  |

### Register `gen_bp_clamp`

Genlock back-porch clamp: delay of one horizontal sync time, width 0 and edge 1 in every shipped format.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 25:16 | `width` | inferred |  | odsy binary analysis of the shipped display driver |  |
| 15:1 | `delay` | inferred |  | odsy binary analysis of the shipped display driver |  |
| 0 | `edge` | inferred |  | odsy binary analysis of the shipped display driver |  |

### Register `gen_clocking`

Genlock clocking and horizontal-rate divide; 0 in every shipped format.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:2 | `hrate_div` | inferred |  | odsy binary analysis of the shipped display driver |  |
| 1:0 | `clocking` | inferred |  | odsy binary analysis of the shipped display driver |  |

### Register `genlock_ctl`

Genlock control. The timing load writes the structure's word here after
enabling the genlock interrupt source, and the genlock handler continues
only when bit 6 is set, which reads as a genlock-enabled flag (inferred).
While the clock is being reprogrammed
the word is held at 0.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7 | `test` | inferred |  | odsy binary analysis of the shipped display driver |  |
| 6 | `enabled` | inferred |  | odsy binary analysis of the shipped display driver |  |
| 5:4 | `source_select` | inferred |  | odsy binary analysis of the shipped display driver |  |
| 3:2 | `mux_b` | inferred |  | odsy binary analysis of the shipped display driver |  |
| 1:0 | `mux_a` | inferred |  | odsy binary analysis of the shipped display driver |  |

### Register `genlock_status`

Genlock status, read only. The handler returns if bit 0 is clear. Bit 1
selects the branch that reprograms the clock part: set takes the "lost"
branch, clear the "got" one. The handler's own message calls bit 0 the
generator state; what bit 1 means beyond selecting the branch is unknown,
so the name valid is a guess.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 1 | `lost` | inferred |  | odsy binary analysis of the shipped display driver |  |
| 0 | `valid` | inferred |  | odsy binary analysis of the shipped display driver |  |

### Register `mode_table`

Display-mode table: one mode word per display id. The kernel's start-up
writes 40 words, ids 0 to 39 (32 main, 8 overlay); the X module's tables
carry ids 0 to 23 and 32 to 36, and a guest program wrote id 37, so the
upper bound beyond 39 is unknown. Type-7 (retrace-
synchronised) FIFO writes. Ids below 32 are the window ids that double-
buffer; bit 30 of the caller's mode is a software buffer flag the kernel
strips before the write. For ids below 32 the colour-map group is bits
8:4, for ids from 32 up it is bits 7:3, and bit 0 of an overlay-range word reads as the overlay enable (inferred from the one guest
program that writes them, where it is set; no board read shows it). Bits 12:9 are a four-bit display
format: 0xc, 0xb, 0xa, 0x9 and 0x6 are RGB at 4, 5, 8, 10 and 12 bits a
channel, 0xf and 0x8 are 8-bit colour index and 0xe, 0x3 and 0x7 12-bit
colour index. The codes are established as values and their mapping to
width is inferred from which visual each table row serves. Bits 24:13
are four 3-bit groups placing the colour in the board pixel (inferred).
Colour-map
group 26 appears on every TrueColor mode and is read as the gamma map. A
published driver sets two bits among 31:25 (bits 31 and 28) in the one
word it writes to all entries; no shipped mode word has either set and
what they do is unknown.

Array of 40 registers, stride 1.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:25 | `top` | unknown |  | odsy binary analysis of the shipped display driver |  |
| 24:13 | `layout` | inferred |  | odsy binary analysis of the shipped display driver |  |
| 12:9 | `pixel_format` | inferred | ci12_b=3, rgb12=6, ci12_c=7, ci8_b=8, rgb10=9, rgb8=10, rgb5=11, rgb4=12, ci12_a=14, ci8_a=15 | odsy binary analysis of the shipped display driver |  |
| 8:4 | `cmap_group` | established | gamma=26 | odsy binary analysis of the shipped display driver |  |
| 3:0 | `low_code` | unknown |  | odsy binary analysis of the shipped display driver |  |

### Register `cmap_unit_ctl`

Colour-map unit configuration. Start-up writes 0; the timing load stores
a flag bit of the timing load, the same flag it stores to the second
scan configuration register in generated/c/pbj.h.

### Register `cmap_override`

Red, green and blue overrides of the colour-map unit, in that order.
Start-up writes 0 to each.

Array of 3 registers, stride 1.

## Test vectors

A vector is a value recorded from a source. An example only shows the layout.

| Target | Value | Kind | Decoded |
|---|---|---|---|
| `cmap` | 0x3ff80000 | example | r=1023, g=512, b=0, top=0 |
| `cursor_pos` | 0x640032 | example | x=100, y=50 |
| `mode_table` | 0x4b59a6 | vector | low_code=6, cmap_group=26, pixel_format=12, layout=602 |
| `mode_table` | 0x4b5f00 | vector | low_code=0, cmap_group=16, pixel_format=15, layout=602 |
| `mode_table` | 0x5213a6 | vector | low_code=6, cmap_group=26, pixel_format=9, layout=656 |
| `mode_table` | 0x521590 | vector | low_code=0, cmap_group=25, pixel_format=10, layout=656 |
| `mode_table` | 0x600da6 | vector | low_code=6, cmap_group=26, pixel_format=6, layout=768 |
| `mode_table` | 0x9659a7 | vector | low_code=7, cmap_group=26, pixel_format=12, layout=1202 |
