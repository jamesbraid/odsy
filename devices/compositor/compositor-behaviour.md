# Compositor: attachment, probe, use and what is observed

How the compositor is found, reached and driven, and what real boards report. Release IRIX 6.5.30m, IP30 and IP35 `odyssey.a`, `usr/gfx/gfxinfo`, the X module `odyssey.so` and the `STINGRAY` install files. Labels: **established** (code or file read), **observed** (published captures), **inferred**, **unknown**. Registers are in [compositor-registers.md](compositor-registers.md); the probe's routine-level entries are in [the compositor probe](../../software/kernel/compositor-probe.md), the firmware files in [compositor install files](../../software/firmware/compositor-files.md) and the X module routines in [odyssey-so-reads.md](../../software/xsgi/odyssey-so-reads.md).

## Where it sits and how it is reached

- **Two-wire bus only, software expectation.** Every access the shipped software makes is an I2C transfer. The compositor answers at chip address bytes `0xaa` (write) and `0xab` (read) for the CCX logic, `0xac` and `0xad` for CTX, and `0xd4` and `0xd5` for the CHIC flash controller (the table headings in [compositor-registers.md](compositor-registers.md)). The driver reaches it over the option port (display addresses `0x2740`/`0x2741`) once the option-card probe has run, which is the normal case, and over the main port (`0x2780`/`0x2781`) only when that probe was skipped. The port controller is [i2c-controller.md](../pbj/i2c-controller.md).
- **Two routes from software, established.** The kernel probes it at back-end initialisation (below). The X module sends a register request (address byte, register, data) over the device `/hw/compositor/N` with a private request (`0x636d7004`, a 20-byte request) when the board's compositor word names a USB-attached compositor link; every other case goes to the board kernel with request `0x6f640025` ([odyssey-so-reads.md](../../software/xsgi/odyssey-so-reads.md)). A write to a compositor on the board's own ports whose word has bits 2:1 set is dropped with nothing sent.
- **Identification record, established.** A separate 76-byte record holds length-prefixed strings read from a serial store at I2C device byte `0x52` (manufacturer, product name, serial number, part number) after the compositor probe succeeds, or filled by the X module from a board offset in compositor register 3 and handed to the board with request `0x6f640027`.

## Probe and bring-up

**Established** (disassembly of the IP30 and IP35 kernel, identical in both for the two compositor routines; the I2C routines differ in one displacement for a driver-state flag).

1. Back-end initialisation zeroes the compositor word (board record +700), then reads compositor register `0x57` as a 32-bit word: chip byte `0xaa` selects the register, `0xab` reads it. One channel is tried, or each of two in turn when the option-card halfword is 3, stopping at the first success. The channel selection on the option board is an I2C write sequence on the option port whose failures the probe ignores.
2. A read fails when the start with `0xaa`, the register-number byte, or the repeated start with `0xab` is not acknowledged. Acknowledge is status bit 8 clear. After each address byte (every start, including the repeated one) the driver polls bit 8 up to 400 times, 100 microseconds apart, so a refused byte costs 40 ms. The register-number byte is different: bit 8 is sampled once after the transfer-done wait. A failure on every channel stores 0 in the compositor word.
3. Success stores the register value with bits 3:1 replaced by its bits 1:0 shifted up, bit 3 set to the channel number and bit 0 forced to 1. An empty register therefore gives the word `0x1`: port 0, channel 0, type 0.
4. When the probe succeeds with type 0 in bits 31:28 and bits 2:1 clear, the kernel reads the identification record (device byte `0x52`) with the same channel choice. If that read fails the compositor word is zeroed again, so a compositor is reported only if both the register read and the identification read succeed. A successful read leaves family byte `0xff` in the record. With a nonzero port or type 1 the identification read is skipped.
5. A failed data phase of the final four-byte read is not reported as a failure (the helper returns success without storing the result): a quirk of the driver, **established**; its effect on the stored word is **unknown**.

The option-card probe is separate: it reads register 0 of the device at I2C address `0x1f` on the option port, and low nibble 3 selects the dual-channel halfword used above.

## What gfxinfo prints

**Established.** gfxinfo prints the compositor block only when the word at offset 500 of the 588-byte reply to board-information request `0x66` is nonzero. `Compositor port P attached to channel C nic 0x...` reads P from bits 2:1 and C from bit 3; when bits 31:28 are 1 the line starts `USB Compositor N`, N being bits 15:8 minus 1. The `nic 0x...` value is a `%p` of an address 512 bytes into gfxinfo's own reply buffer, not board data: it is `0x1004a768` in most captures and `0x1004a72c` in one, and carries no information about the compositor. `CMP:` lines print only in verbose mode: `CMP:  No NIC serial number available.` when the record is zero, `CMP:  NIC #:` plus the serial, part and name strings when it is filled.

## What real boards report

**Observed.** Across 99 published gfxinfo and hinv records of an Odyssey board (forum threads 86, Usenet posts 5, web pages 8; Octane2 34, Fuel 28, Octane 10, Tezro 8, Onyx 350 5, Origin 350 2, machine not recorded 12; emulator captures excluded), 95 print no compositor line, so their compositor word was zero, and 4 do:

| Machine | Lines |
| --- | --- |
| Octane2, dual-channel option (two captures) | `Compositor port 0 attached to channel 0` |
| Fuel | `Compositor port 1 attached to channel 0`, `CMP:  No NIC serial number available.` |
| Onyx 350 | `USB Compositor -1 port 0 attached to channel 0`, `CMP:  NIC #:` with a real serial |

The dual-channel option does not imply a compositor: 26 of the 28 records that print `Dual Channel Display option` print no compositor line. The Onyx 350 record shows a type-1 word with a real serial, which the probe's skip path cannot produce on its own; where that serial came from is **unexplained** by the probe path.

**Inferred.** A board with no compositor leaves at least one probe transfer unacknowledged or the identification read failing, since those are the only driver paths that store a zero compositor word after a completed initialisation. The simplest reading is that the compositor's chip address gets no answer and status bit 8 stays set, as on an open-drain bus with no device.

## How the X module drives it

**Established** (X module reads in [odyssey-so-reads.md](../../software/xsgi/odyssey-so-reads.md)); the module takes the compositor timing and tiling paths only when the board's compositor word is set.

- **Tile windows.** For tile k from 0 to 3 it writes register `0x23 + k` (two coordinates, each divided by 4 and masked to ten bits) and register `0x27 + k` (two 12-bit values), in the order `0x23`, `0x27`, `0x24`, `0x28`, `0x25`, `0x29`, `0x26`, `0x2a`, with bit 5 of register 0 cleared before and set after.
- **Genlock.** From a sync-format file it writes registers `0x40` to `0x44` and `0x50`, then writes the external clock devices (`0x4c`) through register `0x55`, which carries the device address, sub-register and data in three writes.
- **Pixel clock.** The pixel clock of a compositor format must be at least 100 MHz and below 210 MHz. The module searches a divider n from 3 to 129 and a multiplier m so that m x 12 / n lands nearest the target, and writes the external clock chips at `0x4c` and `0x70`. The arithmetic is in the entry for `odsyLoadCompositorTiming` in [odyssey-so-reads.md](../../software/xsgi/odyssey-so-reads.md).
- **Numbering.** It numbers every open compositor by writing register `0x5a` with the one-based entry number shifted left 8.
- **Flash.** The updater `cmp_flash` writes the programmable-logic images through the CHIC registers; the images are `ccx.mcs` (flash `0x0`, version 1.2.2) and `ctx1.mcs` (flash `0x188000`, version 1.0.0) in the install of this release ([compositor install files](../../software/firmware/compositor-files.md)).

## What the published user's guides say

007-4602-003 (Scalable Graphics Compositor User's Guide), printed pages 2 to 4, with 007-4602-001 and -002 and 007-4489-001 held; they describe the product the software calls the compositor, with VPro V12 boards as its InfinitePerformance pipes. **Established** as statements of the document. The compositor has four DVI single-link digital video inputs of up to 165 MHz pixel clock each, combined into one digital output; a selectable pixel-averaging (antialiasing) mode that averages two or four pipes; a spatial composition (tiling) mode in which each pipe renders a predefined part of the display, selected by the Initial Tiling Mode, including a stereo mode with 24-bit images for each eye; one analog output of up to 200 MHz; a stereo-sync connector; an advanced csync and a genlock connector to the pipes; swap-ready connectors that synchronise the compositor's buffer swaps to the pipes' (four on InfinitePerformance); one USB type B up connector to the host and four type A down connectors to further compositors. A format chosen for the graphics board must have the same frame rate and total line count as the compositor's (p. 64). The pipe-to-compositor video is DVI, not a bus the host programs; the USB link is the register path the X module uses (above). The guides give no register, reset or byte-order information and no interrupt or DMA: the registers are known only from the compositor test program ([compositor-registers.md](compositor-registers.md)).

## Revisions

The probe and register read are byte-identical in the IP30 and IP35 kernels. Only 6.5.30 kernels were read: whether releases before 6.5.30 (most captures date from 2010 to 2015) run the same probe is **unknown**; a pre-6.5.30 kernel's `odyssey.a` or published driver log would settle it.

- **Hardware editions named by the guides, established as the documents' statements.** The 2002 guide 007-4489-001 describes the scalable graphics compositor with one swap-ready connector, stereo sync and genlock, no USB connector, and the Initial Tiling Mode choices quadrants, horizontal stripe, vertical stripe and pixel average. The 2003 guide 007-4602-001 calls the unit "rev. B" and adds four per-pipe swap-ready connectors (IP SWAP READY 0 to 3), the USB type B up and four type A down connectors, and a Stereo tiling mode (two pipes, one per eye). The guides state nothing about registers, so which register or chip behaviour differs between the two editions is **unknown: no shipped software or published source depends on it**.
- **What software does with a version, established.** `cmp_flash` compares the version text of each image in the install's `VERSION` file with the record in the flash (`cmp_needs_replacing` at 0x100035c0: the first nine characters, same FPGA and configuration number) and rewrites the image on any difference, newer or older, though its usage text says it replaces only older images; `-F` skips the test ([compositor install files](../../software/firmware/compositor-files.md)). Which register or behaviour differs between image versions 1.2.2 and 1.0.0 is not stated anywhere: **unknown: no shipped software or published source depends on it**.
- **Nothing else reads a revision.** The probe reads only register `0x57` (port and type bits, above). The register tables have no revision register: `CTX_ID` has the single expected value `0x86b7` and the CCX table has none ([compositor-registers.md](compositor-registers.md)). The identity record's "REV NO" string is stored by `readCompositorNIC` in the diagnostic and, as far as the routines read, not tested (**inferred**). `hinv` prints the USB compositor with a fixed "revision 1.5" in its format string, not a value read from the board. Routes tried: the 6.5.30 kernel and X module reads, `sting`, `cmp_flash`, `hinv`, and the four held guides.

## What stays unknown

- What a board without a compositor returns on the wire (a refused address byte, a floating bus, or a stuck engine state), how long the real probe takes to give up, and which of its three transfers is the first to fail. A bus-level trace of a V12 without the option, or a published driver log of the probe result, would settle these.
- What register `0x57` holds above bits 31:28 and 1:0 on a fitted board; a fitted board's `gfxinfo -vv` settles it only for the configurations it shows.
- The pixel arithmetic inside the compositor beyond the published modes: what the averaging and tiling do bit for bit.
- The byte order of the four register bytes on the wire. The driver stores the first byte received as the least significant of the word ([driver functions](../../software/kernel/driver-functions.md), `odsy_i2c_read_comp_reg4`), which is a software expectation; a trace of a fitted board is the route.
- Whether the compositor raises any interrupt or masters any DMA: none was found in the driver read (all transfers are I2C and poll the port status) and the four held guides (007-4489-001, 007-4602-001, -002 and -003, full text) mention neither, so **inferred** none of either. Absence in a user's guide is weak evidence, since the guides give no register-level description at all.
- Reset values: the table defaults in [compositor-registers.md](compositor-registers.md) are the values the diagnostic expects; that they equal the chips' reset values is **inferred**.
