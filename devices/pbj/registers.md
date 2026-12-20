<!-- generated from devices/pbj/registers.toml by defs-gen - do not edit, change the source -->
<!-- SPDX-License-Identifier: BSD-3-Clause -->
<!-- defs-gen 5 -->
<!-- input sha256 07475fa6f6cbfa15836beb214bd9cb71903205a2ea81911e0f0feb3ffec18db0 -->

# VPro (Odyssey) PB&J display back end (publish-safe subset)

Host-interface, I2C and scanout-buffer registers of the Odyssey board, and the header word that frames a display FIFO write.

Unit `pbj`, macro prefix `PBJ`.
Default source: odsy binary analysis of the shipped display driver.

Every item has a grade: established, observed, software expectation, inferred, approximation or unknown. A grade says how the item was derived from its source; it does not claim the item was measured on silicon.

## Address spaces

| Space | Offset unit | Description |
|---|---|---|
| pbj_regs | register index |  |

## Registers

| Register | Offset | Access | Width | Count | Space | Reset | Grade | Source |
|---|---|---|---|---|---|---|---|---|
| `hif_ctl` | 0x2700 | rw | 32 |  | pbj_regs | unknown | established | odsy binary analysis of the shipped display driver |
| `id` | 0x2701 | r | 32 |  | pbj_regs | unknown | established | odsy binary analysis of the shipped display driver |
| `i2c_opt_ctl` | 0x2740 | rw | 32 |  | pbj_regs | unknown | established | odsy binary analysis of the shipped display driver |
| `i2c_opt_data` | 0x2741 | r | 32 |  | pbj_regs | unknown | established | odsy binary analysis of the shipped display driver |
| `i2c_main_ctl` | 0x2780 | rw | 32 |  | pbj_regs | unknown | established | odsy binary analysis of the shipped display driver |
| `i2c_main_data` | 0x2781 | r | 32 |  | pbj_regs | unknown | established | odsy binary analysis of the shipped display driver |
| `fb_base_b` | 0x2800 | w | 32 |  | pbj_regs | unknown | established | odsy binary analysis of the shipped display driver |
| `fb_base_a` | 0x2801 | w | 32 |  | pbj_regs | unknown | established | odsy binary analysis of the shipped display driver |
| `scan_width` | 0x2802 | w | 32 |  | pbj_regs | unknown | inferred | odsy binary analysis of the shipped display driver |
| `scan_height` | 0x2803 | w | 32 |  | pbj_regs | unknown | inferred | odsy binary analysis of the shipped display driver |
| `scan_cfg_a` | 0x2804 | w | 32 |  | pbj_regs | unknown | established | odsy binary analysis of the shipped display driver |
| `scan_cfg_b` | 0x2805 | w | 32 |  | pbj_regs | unknown | inferred | odsy binary analysis of the shipped display driver |
| `scan_cfg_c` | 0x2806 | w | 32 |  | pbj_regs | unknown | established | odsy binary analysis of the shipped display driver |
| `fb_pitch` | 0x2807 | w | 32 |  | pbj_regs | unknown | inferred | odsy binary analysis of the shipped display driver |
| `fb_depth` | 0x2809 | w | 32 |  | pbj_regs | unknown | inferred | odsy binary analysis of the shipped display driver |
| `dcb_ctl` | 0x2b00 | w | 32 |  | pbj_regs | unknown | inferred | odsy binary analysis of the shipped display driver |

### Register `hif_ctl`

Host-interface control of the display chip. The timing load puts the
first clock-select field of the timing load in bits 14:12 and the second
in bits 17:15 of the word read back from this register, then writes it
twice: with bit 18 clear before the clock is programmed and with bit 18
set after a 100 ms wait. Start-up first writes 0x0006d3e0 (both selects
5, bit 18 set, low bits 0x3e0); that is a driver-written start value,
not a reset value. The format compiler names the two fields the DDC
speed (bits 14:12) and the I2C speed (bits 17:15); the code-to-divider
table is in [i2c-controller.md](i2c-controller.md).

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 18 | `clock_run` | established |  | odsy binary analysis of the shipped display driver |  |
| 17:15 | `clock_sel_b` | established |  | odsy binary analysis of the shipped display driver |  |
| 14:12 | `clock_sel_a` | established |  | odsy binary analysis of the shipped display driver |  |
| 11:0 | `low_bits` | unknown |  | odsy binary analysis of the shipped display driver |  |

### Register `id`

Identification word. Bits 2:0 are the chip version the board information
block reports. Bit 10 is tested at start-up: when it is clear, the
driver probes the option port on the second I2C controller for a dual-
channel display option, so a set bit 10 is read as "no option card"
(inferred).

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 10 | `no_option` | inferred |  | odsy binary analysis of the shipped display driver |  |
| 2:0 | `version` | established |  | odsy binary analysis of the shipped display driver |  |

### Register `i2c_opt_ctl`

Two-wire master control, option port (port 1; the first of the port's two
registers, the second is the status word). The driver keeps a shadow
word, changes bits in it and writes the whole word to the display FIFO
as a type-3 header for this register plus the shadow; it reads the register
back through the read window (first word of the slot, not the second) only
to refresh the shadow before a transfer. A transfer is a write of
this word with bit 9 set, plus the data byte in bits 7:0, bit 12 for
a byte sent as master, bit 8 for a start condition, bit 11 for a stop
condition. The clock rate is not here: the timing load puts a three-bit
divider code in each of two clock-select fields of `hif_ctl`; which
field clocks which port is not shown by the driver. Sequence: [i2c-controller.md](i2c-controller.md).

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 24:18 | `slave_addr` | inferred |  | odsy binary analysis of the shipped display driver |  |
| 17 | `slave_en` | established |  | odsy binary analysis of the shipped display driver |  |
| 14 | `force_idle` | established |  | odsy binary analysis of the shipped display driver |  |
| 13 | `force_stop` | established |  | odsy binary analysis of the shipped display driver |  |
| 12 | `send` | established |  | odsy binary analysis of the shipped display driver |  |
| 11 | `stop` | established |  | odsy binary analysis of the shipped display driver |  |
| 10 | `nack` | established |  | odsy binary analysis of the shipped display driver |  |
| 9 | `xfer` | established |  | odsy binary analysis of the shipped display driver |  |
| 8 | `start` | established |  | odsy binary analysis of the shipped display driver |  |
| 7:0 | `data` | established |  | odsy binary analysis of the shipped display driver |  |

### Register `i2c_opt_data`

Two-wire master status, option port. Read only through the window; the
driver copies it into a shadow word and tests bits of the shadow. Bit 9
(transfer done) is polled after every byte, bit 8 holds the acknowledge
bit of the last byte sent (set: not acknowledged), bit 22 is the bus
busy flag and bits 13:10 are a state field that reads 0 or 10 when the
controller is idle. Low byte: the byte last received. Sequence:
[i2c-controller.md](i2c-controller.md).

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:28 | `next_slave` | established |  | odsy binary analysis of the shipped display driver |  |
| 27:24 | `cur_slave` | established |  | odsy binary analysis of the shipped display driver |  |
| 23 | `abnormal_stop` | established |  | odsy binary analysis of the shipped display driver |  |
| 22 | `busy` | established |  | odsy binary analysis of the shipped display driver |  |
| 21 | `err_21` | established |  | odsy binary analysis of the shipped display driver |  |
| 20 | `err_20` | established |  | odsy binary analysis of the shipped display driver |  |
| 19 | `scl_in` | established |  | odsy binary analysis of the shipped display driver |  |
| 18 | `sda_in` | established |  | odsy binary analysis of the shipped display driver |  |
| 17:14 | `next_state` | established |  | odsy binary analysis of the shipped display driver |  |
| 13:10 | `state` | established |  | odsy binary analysis of the shipped display driver |  |
| 9 | `done` | established |  | odsy binary analysis of the shipped display driver |  |
| 8 | `nack` | established |  | odsy binary analysis of the shipped display driver |  |
| 7:0 | `rx_data` | established |  | odsy binary analysis of the shipped display driver |  |

### Register `i2c_main_ctl`

Two-wire master control, main port (port 0; the first of the port's two
registers, the second is the status word). The driver keeps a shadow
word, changes bits in it and writes the whole word to the display FIFO
as a type-3 header for this register plus the shadow; it reads the register
back through the read window (first word of the slot, not the second) only
to refresh the shadow before a transfer. A transfer is a write of
this word with bit 9 set, plus the data byte in bits 7:0, bit 12 for
a byte sent as master, bit 8 for a start condition, bit 11 for a stop
condition. The clock rate is not here: the timing load puts a three-bit
divider code in each of two clock-select fields of `hif_ctl`; which
field clocks which port is not shown by the driver. Sequence: [i2c-controller.md](i2c-controller.md).

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 24:18 | `slave_addr` | inferred |  | odsy binary analysis of the shipped display driver |  |
| 17 | `slave_en` | established |  | odsy binary analysis of the shipped display driver |  |
| 14 | `force_idle` | established |  | odsy binary analysis of the shipped display driver |  |
| 13 | `force_stop` | established |  | odsy binary analysis of the shipped display driver |  |
| 12 | `send` | established |  | odsy binary analysis of the shipped display driver |  |
| 11 | `stop` | established |  | odsy binary analysis of the shipped display driver |  |
| 10 | `nack` | established |  | odsy binary analysis of the shipped display driver |  |
| 9 | `xfer` | established |  | odsy binary analysis of the shipped display driver |  |
| 8 | `start` | established |  | odsy binary analysis of the shipped display driver |  |
| 7:0 | `data` | established |  | odsy binary analysis of the shipped display driver |  |

### Register `i2c_main_data`

Two-wire master status, main port. Read only through the window; the
driver copies it into a shadow word and tests bits of the shadow. Bit 9
(transfer done) is polled after every byte, bit 8 holds the acknowledge
bit of the last byte sent (set: not acknowledged), bit 22 is the bus
busy flag and bits 13:10 are a state field that reads 0 or 10 when the
controller is idle. Low byte: the byte last received. Sequence:
[i2c-controller.md](i2c-controller.md).

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:28 | `next_slave` | established |  | odsy binary analysis of the shipped display driver |  |
| 27:24 | `cur_slave` | established |  | odsy binary analysis of the shipped display driver |  |
| 23 | `abnormal_stop` | established |  | odsy binary analysis of the shipped display driver |  |
| 22 | `busy` | established |  | odsy binary analysis of the shipped display driver |  |
| 21 | `err_21` | established |  | odsy binary analysis of the shipped display driver |  |
| 20 | `err_20` | established |  | odsy binary analysis of the shipped display driver |  |
| 19 | `scl_in` | established |  | odsy binary analysis of the shipped display driver |  |
| 18 | `sda_in` | established |  | odsy binary analysis of the shipped display driver |  |
| 17:14 | `next_state` | established |  | odsy binary analysis of the shipped display driver |  |
| 13:10 | `state` | established |  | odsy binary analysis of the shipped display driver |  |
| 9 | `done` | established |  | odsy binary analysis of the shipped display driver |  |
| 8 | `nack` | established |  | odsy binary analysis of the shipped display driver |  |
| 7:0 | `rx_data` | established |  | odsy binary analysis of the shipped display driver |  |

### Register `fb_base_b`

Scanout base of the second buffer region, written by the frame-buffer
set-up as a tile count shifted left 9, after rounding the region start
up to a multiple of four. A tile is 16 by 16 pixels. Reading as a
scanout base address is inferred.

### Register `fb_base_a`

Scanout base of the first buffer region, same encoding as the second.

### Register `scan_width`

Written 0 by the frame-buffer set-up, 0 or 1280 by start-up, and the
timing load's active-width value (1280 in the built-in timings, twice
that on one path) by the timing load. Active width in pixels is one
reading; a pan offset fits the same writes (inferred).

### Register `scan_height`

Companion of the width register: 0, 1024 in the full-size form, or the
timing load's active-height value. Active height in lines (inferred,
same caveat).

### Register `scan_cfg_a`

Written from bits 1:0 of timing word 200 by the timing load. The display
page reads it as the interlace mode (inferred from the order of the
standalone library's writes); what the board does with it is unknown.

### Register `scan_cfg_b`

Written by the timing load with the board record's second-channel flag
(1 when bit 4 of timing word 200 is set and the dual-channel option is
fitted, else 0; display README, step 8 of the order of one mode set).
Established as the source; the display page reads it as dual-head mode
(inferred); what the board does with it is unknown.

### Register `scan_cfg_c`

Written from bit 5 of timing word 200 by the timing load (the same flag
the colour-map unit configuration takes). The display page reads it as field-sequential mode
(inferred); what the board does with it is unknown.

### Register `fb_pitch`

Scanout pitch: the frame-buffer width in 16-pixel tiles, rounded up to
an even count. Reading as pitch is inferred from the arithmetic.

### Register `fb_depth`

Scanout pixel size code. The codes the set-up writes are 2 for 8 bits a
pixel, 3 for 16 and 4 for 32 (established as values). The field width is
not known; three bits is the least that holds them, so the field range
is inferred.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 2:0 | `code` | inferred | bpp8=2, bpp16=3, bpp32=4 | odsy binary analysis of the shipped display driver |  |

### Register `dcb_ctl`

Back-end interface configuration. The timing load stores bits 2:0 of
timing word 208 (the format file's display-bus clock speed) here; read as
a clock divider code (inferred), 8 x 2^n by the format compiler's rule
(i2c-controller.md). The field name is a placeholder.
Start-up first writes 0 five times, which may
be a reset or a flush of this register's function (unknown). Nothing
reads it back.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 2:0 | `dcb_clock` | inferred |  | odsy binary analysis of the shipped display driver |  |

## Words

| Word | Width | Grade | Source |
|---|---|---|---|
| `FIFO_HDR` | 32 | established | odsy binary analysis of the shipped display driver |

### Word `FIFO_HDR`

A write is a header word followed by COUNT data words that go to
consecutive register addresses. The kernel normally sends the header and
one data word together as one 64-bit store, header in the high half, and
it pairs any two consecutive words into one doubleword wherever a header
falls, so a decoder must treat the stream as a run of 32-bit words and
not as aligned pairs. established.

The driver waits until the level is at or below 24 minus the entries it
needs, which reads as a 24-doubleword FIFO (inferred; no binary names the
depth). The level is a 7-bit field of a graphics-ASIC register.
established. How deep the hardware really is: unknown (the board page's
display-FIFO fill-wait entry says what would settle it).

Type. Only 3 and 7 are ever sent. Type 7 is used for the display-mode
words, the cursor control word, X server colour-map loads and the cursor
position when cursor control bit 2 is set; type 3 for everything the
kernel loads at start-up or mode set and for the textport colour map.
established as uses. So type 3
is read as apply at once and type 7 as apply at the next vertical blank,
inferred from the pairing of uses. Bits 29:28 are set in both types and
are probably a per-chip target select, one bit each for the two ASICs of
a two-ASIC board (inferred from the name "all" in that driver). Bit 31
is never set. What the part does with a type nibble no software sends:
unknown.

Read-back. Each register address has an eight-byte slot in the window;
the value is in the second 32-bit word of the slot (the I2C routines
read the first word; whether the board returns the value in both halves
is unknown). The window returns what the FIFO last wrote at that
address. A read does not wait for earlier FIFO writes (inferred); the
driver reads only after the FIFO has drained.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:28 | `type` | established | now=3, synced=7 | odsy binary analysis of the shipped display driver |  |
| 27:14 | `address` | established |  | odsy binary analysis of the shipped display driver |  |
| 13:0 | `count` | established |  | odsy binary analysis of the shipped display driver |  |

## Constants

| Constant | Value | Grade | Source | Description |
|---|---|---|---|---|
| `ADDR_BITS` | 0xe | established | odsy binary analysis of the shipped display driver |  |
| `CLOCK_A_REG_DPA_CONTROL` | 0x5 | established | odsy binary analysis of the shipped display driver |  |
| `CLOCK_A_REG_DPA_OFFSET` | 0x4 | established | odsy binary analysis of the shipped display driver |  |
| `CLOCK_A_REG_FEEDBACK_DIV0` | 0x2 | established | odsy binary analysis of the shipped display driver |  |
| `CLOCK_A_REG_FEEDBACK_DIV1` | 0x3 | established | odsy binary analysis of the shipped display driver |  |
| `CLOCK_A_REG_INPUT_CONTROL` | 0x0 | established | odsy binary analysis of the shipped display driver |  |
| `CLOCK_A_REG_LOOP_CONTROL` | 0x1 | established | odsy binary analysis of the shipped display driver |  |
| `CLOCK_A_REG_OSC_DIV` | 0x7 | established | odsy binary analysis of the shipped display driver |  |
| `CLOCK_A_REG_OUTPUT_ENABLE` | 0x6 | established | odsy binary analysis of the shipped display driver |  |
| `CLOCK_I2C_ADDR_A` | 0x26 | established | odsy binary analysis of the shipped display driver | variant <= 0 |
| `CLOCK_I2C_ADDR_B` | 0x58 | established | odsy binary analysis of the shipped display driver | variant > 0 |
| `CLOCK_WRITE_COUNT` | 0x8 | established | odsy binary analysis of the shipped display driver |  |
| `FIFO_DEPTH_DWORDS` | 0x18 | inferred | odsy binary analysis of the shipped display driver |  |
| `READ_SLOT_BYTES` | 0x8 | established | odsy binary analysis of the shipped display driver |  |

## Test vectors

A vector is a value recorded from a source. An example only shows the layout.

| Target | Value | Kind | Decoded |
|---|---|---|---|
| `hif_ctl` | 0x6d3e0 | vector | clock_run=1, clock_sel_b=5, clock_sel_a=5, low_bits=992 |
| `FIFO_HDR` | 0x38000400 | vector | count=1024, address=8192, type=3 |
| `FIFO_HDR` | 0x39000080 | vector | count=128, address=9216, type=3 |
| `FIFO_HDR` | 0x39400080 | vector | count=128, address=9472, type=3 |
| `FIFO_HDR` | 0x39600001 | vector | count=1, address=9600, type=3 |
| `FIFO_HDR` | 0x3964000f | vector | count=15, address=9616, type=3 |
| `FIFO_HDR` | 0x39700040 | vector | count=64, address=9664, type=3 |
| `FIFO_HDR` | 0x39b00001 | vector | count=1, address=9920, type=3 |
| `FIFO_HDR` | 0x70000001 | example | count=1, address=0, type=7 |
| `FIFO_HDR` | 0x79600001 | vector | count=1, address=9600, type=7 |
| `FIFO_HDR` | 0x79604001 | vector | count=1, address=9601, type=7 |
