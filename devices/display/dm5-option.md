# The DM5 graphics-to-video option: the two-wire path from the X module to the video chip

How the VPro stack drives the DMediaPro DM5, the graphics-to-video-out option that sits in a video breakout box (VBOB) and takes the two DVI outputs of the Dual Channel Display (DCD) daughterboard. First configuration only: the IRIX 6.5.30m `odyssey.so` and the 6.5.30 media `odyssey.a` ([references/irix-files.md](../../references/irix-files.md)); the V12 Octane2. The DM5 is not a host-attached board: it has no PIO window, DMA or interrupt, and the only thing the host can do to it is send messages to one I2C slave. [video-sync-hooks.md](video-sync-hooks.md) section 3 has the survey; this page has the byte-level account.

Labels follow [AGENTS.md](../../AGENTS.md): established, inferred, unknown. No hardware was used.

Builds read: `usr/lib/X11/dyDDX/odyssey.so` (N32, sha256 `0fb2a1debd2b3145a2ad962943f7599ca75039a0781fbc8f67f7fa7d5605a600`) and `builds/6.5.30-media/usr/cpu/sysgen/IP30boot/odyssey.a` (member `odsy_ddc.o`, sha256 of the archive `16a46ad763bd9be0bf5634b31cb6a85298e138f5c0f8de6c2987711b1dd5cc67`).

## 1. What the option is

- **Established, published** (*DMediaPro DM5 Graphics-to-Video-Out User's Guide*, 007-4515-001, printed pp. 1-2, 5-6, 9-10): the DM5 daughterboard sits in a VBOB. It needs a VPro V12 or higher with the Dual Channel Display option, IRIX 6.5.16 or later (6.5.16 needs a patch). Two 2-meter DVI cables go from DVI (L) and DVI (R) of the DCD to `DVI IN 0` and `DVI IN 1` of the DM5; the DVI cable to the monitor comes from `DVI OUT`, so the DM5 passes the monitor signal through. The DM5 converts the digital pixels to SMPTE 259M (NTSC and PAL timing) or SMPTE 292M (720p and 1080i) and takes a genlock reference through the VBOB. `dmconf -destination active -vpro format=... -dm5 format=...` starts the output, `gfxinfo` prints "DM5 connected to port 0" when everything is wired, and a power-cycled VBOB needs the `dmconf` command again. Only VBOBs of part 013-2746-004 or later can be upgraded on site.
- **Established** (`gfxinfo`, `dmconf` strings): `gfxinfo` prints "DM5 attached" and "DM5 attached to Dual Channel %d"; `dmconf` has a "DM5 Format:" menu with twelve formats (1080i 50, 59.94 and 60, 1080p 23.98, 24 and 25, 1080psf 23.98, 24 and 25, 525i 59.94, 625i 50, 720p 60) and refuses an area that is not inside the VPro area ("DM5/DM7 area must be fully contained within VPro area"). The same `dmconf` carries the DM7 (a different board, the PCI GVO option).

## 2. The request and its framing

**Established** (`odsyLoadDenali..NC`, `odyssey.so` 0x16e0390 to 0x16e0cc8, read in full; `odsy_i2c_cmd`, `odsy_ddc.o` 0x2314, the command 16 path 0x2914 to 0x2a60). Every DM5 write is one `ioctl(fd, 0x6f640021, request)` of a 48-byte block: halfword 1 at +0, command 16 (write the video chip) as a halfword at +2, one command byte at +6, the port 1 as a word at +8, the payload length in bytes at +16 (four bytes per payload word), a pointer at +24 to the payload words, and the acknowledge mode 1 as a halfword at +40. Command 15 reads the chip.

The kernel turns it into this message, to the slave at I2C address 0x77 (bytes 0xee for a write, 0xef for a read): byte 0 is the payload word count plus 2, byte 1 is 0, byte 2 is the command byte of the request, then the low byte of each payload word. It sends the count plus 3 bytes with `odsy_i2c_write_denali` and then stops the transfer. So a request with command byte 0xa4 and the words 1 and 7 is `04 00 a4 01 07` on the wire. A reply read (`odsy_i2c_read_denali`, [driver-functions.md](../../software/kernel/driver-functions.md)) takes the first byte as the length (a 5 is treated as 10) and then up to 32 bytes.

**Established** (the lines before the write at `odsy_i2c_cmd` 0x2914): when the board record's Denali word (+704) is not 4 the kernel first reads register 5 of the option card's clock part (address byte 31), writes register 0 as 16 and register 5 as the old value with bit 5 cleared, and only then sends the message; when the word is 4 it skips that and takes the second mutex pair instead. What the clock part's registers do is **unknown**; **inferred** from the sequence that they route the option port to the DVI connector's control channel.

## 3. What the X module sends

**Established** (`odsyLoadDenali..NC`, as read; "pairs" are the high and the low byte of one word of the combination block, each as its own payload word; m is the block's word at +0x1484, the SD branch is taken when m is 12 or 13, the two standard-definition formats of the table below). Ten requests, in this order:

| # | Command byte | Payload words | SD differences |
|---|---|---|---|
| 1 | 0xa4 | 1, 7 | 3, 7 |
| 2 | 0xa4 | 3, 10 | 1, 9 |
| 3 | 0xa2 | 16 words: 5; the pairs of block words +0x14a4, +0x14a8, +0x14ac, +0x14b0, +0x14b4 and +0x14b8; then block words +0x14bc and +0x14c0; then 5 when m is 2, 3, 5, 7, 10 or 15, otherwise 4 | first word 6; the +0x14b8 pair is decreased by 1 first when m is 12; last word 1 |
| 4 | 0xa1 | 1 word: 176 when block word +0x300 is 1, otherwise 128 | 8 when that word is 1, otherwise 11 |
| 5 | 0xa0 | 3, 1 | 3, 2 |
| 6 | 0xa9 | 4 words: pairs of block words +0x148c and +0x1490 (the input rectangle origin) | same |
| 7 | 0x9d | 1 word: block word +0x14c8 | same |
| 8 | 0xa0 | 2, 1 | 2, 2 |
| 9 | 0x99 | 1 word: block word +0x1488 | same |
| 10 | 0x98 | 14 words: the pairs of block words +0x14a4 to +0x14b8 (the same pairs as request 3), then block words +0x14bc and +0x14c0 | same |

A failure of any request prints "odsy I2C sendbytes platform param: ioctl failed. command = 0x%x retval = %d" and ends the routine; the routine then copies the block's rectangle, sync and gamma words into the head table. Two other routines use the chip: `odsySetChannelInputRectangle..IC` (0x156f690) sends command byte 0xa9 with the four pair words, and the screen control 11 in `odsySetCntrl..ID` (0x16a56d0) sends 0x9b with one word, 1 or 0, for blanking ([odyssey-so-reads.md](../../software/xsgi/odyssey-so-reads.md)). The word values are **established** as above; which block words are the format timings and which the pixel clock is **inferred** from the 14-byte info block having the same size as the one the InfiniteReality firmware builds.

**Established** (`usr/gfx/dmconf`, sha256 `c575ec8d95fcd01d2febfb0851b9bcacabb66e2882b983ac61976d130a516ae7`; the string-to-number routine at 0x1000d880, its caller at 0x1000e234, and `vfcModifyDmxCombination` at 0x10010260). The `format=` string of the graphics-to-video output becomes the parsed command's word +0x16c4, and `vfcModifyDmxCombination` copies it to block word +0x1484. So m is:

| m | `format=` | m | `format=` |
|---|---|---|---|
| 1 | `1080I_5994` | 8 | `1080P_25` |
| 2 | `1080I_60` | 9 | `1080PsF_2398` |
| 3 | `1080I_50` | 10 | `1080PsF_24` |
| 4 | `720P_5994` | 12 | `525I_5994` |
| 5 | `720P_60` | 13 | `625I_50` |
| 6 | `1080P_2398` | 14 | `1080P_2997` |
| 7 | `1080P_24` | 15 | `1080P_30` |

No string gives 11, and the menu's 1080psf 25 has no command-line spelling in this binary.

## 4. The same command set on the InfiniteReality side

**Established** (read in the chips repository's TVO pages from the display-generator firmware): the InfiniteReality firmware sends the HD GVO breakout box packets with the same framing (`DoDGRqstVBOBCommand`: length byte, zero byte, command byte, payload bytes) to the same slave: it writes to 0xee and uses 0xef only for reply reads, as the VPro driver does, and its configuration packets use the same command bytes: 0x98 with a 14-byte format info block, 0x99 with a format byte, 0xa0 with the pairs (2, Z) and (3, Z), 0xa2 with a 16-byte payload, 0xa4 with the pairs (1, 7) and (3, 10) for HD and (3, 7) and (1, 9) for SD, and 0x9b for blanking. The values of the 0xa0 and 0xa4 requests above equal the firmware's, case by case. **Inferred**: the receiving device behind the DVI cables is the same on both, the VBOB's control processor, which the VPro driver calls "Denali"; the TVO packets' second byte (1 rather than 0) and the commands 0x9a and 0xa4 index 8 appear only on the InfiniteReality side.

## 5. What a model needs

1. An I2C slave at 0x77 on the option port that acknowledges the messages above; the port is reached only when the option card's identity (I2C address 0x1f, low nibble 3 for a dual channel card) and the clock part's registers 0 and 5 are modelled ([video-sync-hooks.md](video-sync-hooks.md)).
2. A presence answer: the probe (`odsy_probeDenaliChannel`, [kernel-objects.md](../../software/kernel/kernel-objects.md)) writes the bytes 2, 0 and 0x40, a message with command byte 0x40 and no payload, and polls for a status of 10 (**established**, `odsy_probeDenaliChannel` in [driver-functions.md](../../software/kernel/driver-functions.md): it sends 0xee with the three bytes, waits 300 microseconds, then polls up to ten times, 10 microseconds apart; it stores 4 as the result for the main port, which is **inferred** to be the value of the board record's Denali word that section 2 tests against 4). `odsyLoadDenali..NC` runs only when the board record's word at +0x1d0 and the block's word +0x1484 are both nonzero ([odyssey-so-reads.md](../../software/xsgi/odyssey-so-reads.md)).
3. Nothing for video data: the pixels travel over the DVI cables, not the host.

## Unknown

| Item | Settled by |
|---|---|
| What each command byte does in the VBOB; the meaning of the +0x14a4 to +0x14c0 block words | the VBOB operating firmware (not in any held package) or a bus capture |
| What the option card clock part's registers 0 and 5 select | the card's schematic or a capture of the two-wire port |
| Which VBOB firmware answers the presence message, and what the 5-to-10 length rule is for | the VBOB firmware |
