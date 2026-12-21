# What a VPro driver must supply that it cannot compute

An index for an OpenGL and display driver author: every image or table the 6.5.30m software loads onto a V6 to V12 board, where it lives, how big it is, where it goes and which page holds the reading. Release IRIX 6.5.30m, IP30 and IP35. "Recorded" cites the page and the commit that last changed it. Labels follow [array-or-image.md](array-or-image.md): **established**, **observed**, **software expectation**, **inferred**, **approximation** or **unknown**. Items marked "read here" were re-read for this index.

## Transform microcode

| Item | Holder and size | Goes to | Sequence | Recorded |
|---|---|---|---|---|
| Kernel array `buzz_ucode` | `odyssey.a(odsy_init.o)` `.data` +0x7d0, 27196 bytes (2266 records of 12 bytes and `ffffffff`); IP30 and IP35 identical, SHA-256 `9955bc1b...`; also in both PROMs | instruction RAM 0 to 2047 (first 2048 records only) | `odsyInitCfifo`: `0x2e008380`, `0x2600807f`, `0x27008000`, then per record six words `0x40008000 \| enc(h)` (h5 first), then `0x000007f0_3b9aca00`; gated on board ID word +0x201594 = `0x003d0046`. **established** | [buzz_ucode.md](buzz_ucode.md) 92949a97, [firmware-images.md](../firmware/firmware-images.md) be7017d9 |
| `buzz_xform.bin` | `usr/gfx/ucode/ODSY/`, 33528 bytes = 2794 records, SHA-256 `a0201d88...`; the array plus 99 records at 792 and 429 at the end | RAM 0 to 2046 at start, rest paged | `gfxinit` (`odsy_init` 0x1000e2c4 of `usr/gfx/gfxinfo`) maps it, ioctl 0x6c with {byte length, user pointer, disable flag}; `gf_OdsyDownload` (`odsy_ucode.o` 0x130) requires length divisible by 12 and under 4094 records, copies it to the board's shadow (board record -31400, count -31404), calls `odsyDownloadUcode(board, 0, 0, min(n, 2047))`: `0x27008000 \| enc(a)` then six words per record. Read here. **established** | [array-or-image.md](array-or-image.md) 7588c27c, [firmware-images.md](../firmware/firmware-images.md), [vpro-tool-functions.md](../userland/vpro-tool-functions.md) 0c9899d5 |
| Overlay window | the same image, records 1799 up | RAM 1848 to 2047, at most 199 records | `AddProgram` rewrites addresses; `__glOdysseySetProgram` (libGLcore) and the kernel's `odsySetProgram` load from the image or the shadow, then patch record and sequencer registers 0x33, 0x29, 0x2a, 0x2c. **established** | [buzz_isa.md](buzz_isa.md) 1feb5260 "Overlays", [driver-functions.md](../kernel/driver-functions.md) 0c9899d5 |
| Per-context patch record | shadow image, one record at hardware-state word +11064 | the RAM address in that word | written back from the shadow when a context is switched out; failure kills the process ([partial-command-recovery.md](../kernel/partial-command-recovery.md)). Read here. **established** | this index |
| Library routine table | N32 `libGLcore.so` `.rodata` 0x0daeee90 (24-record program table) | selects entries | [buzz_routines.md](buzz_routines.md) 92949a97 | |
| Diagnostic image `diagxform.bin` | `odydiags` 6.5.15, a different program | not a driver input | | [firmware-images.md](../firmware/firmware-images.md) |
| `ODSY/nile_xform.bin` | named by `gfxinit` for board variant 2 ("BUZZ N") | | not in any install read: **unknown** whether it exists | [vpro-tool-functions.md](../userland/vpro-tool-functions.md) |

A driver started from the PROM's console needs no microcode at all: both PROMs load the array ([bringup-without-prom.md](../kernel/bringup-without-prom.md) 64025f1a). Which routines the generic path needs and what only the image holds: [array-or-image.md](array-or-image.md).

## Video timing

| Item | Holder | Format | Recorded |
|---|---|---|---|
| Per-format files | `usr/gfx/ucode/ODSY/vof/*.vfo`, 71 files, 660432 bytes together | big-endian XDR symbol database (tag `sdb `, field count at +128, name-table offset at +136; entries are name length, padded name, type, array length, value offset). `1280x1024_60.vfo`: 8440 bytes, 174 fields: type codes 2 (134), 17 (29), 10 (5), 15 (4) and 7 (2); the file does not name the codes, so reading them as integer, double, boolean, string and array is **inferred**. **LineSeqTab** (270 entries) and **FrameTab** (22 entries) are type 7, unsigned 16-bit, one word each on the wire, so the kernel's 16-bit line and frame tables are these arrays unchanged. Read here | [display-files.md](../video/display-files.md) 76c0b5b6 (every field of every file), [display README](../../devices/display/README.md) 059e7e7a |
| 320-byte timing structure | built by `odsyLoadTimingTable` in `odyssey.so` from the `.vfo` fields; consumed by `gfP_OdsyBRDMGRloadTimingTable` | field-by-field offsets, sources and display-FIFO destinations; order of one mode set | [display README](../../devices/display/README.md) 059e7e7a |
| Frame and line table semantics | `LineSeqTab`, `FrameTab`, pixel clock after the frame table | entries 16-bit, even entry in the low half; bits 14:8 duration, bits 6:0 level of the generator outputs A14 to A20, bit 7 "event follows" | [display README](../../devices/display/README.md), [video-sync-hooks.md](../../devices/display/video-sync-hooks.md) 84065899 |
| Rules of the format compiler | `usr/gfx/ucode/vfc/rules/*.def`, so a driver can compute a timing the files lack (pixel clock 12 to 202.6 MHz, 640 to 4096 pixels wide) | | [video-format-sources.md](../video/video-format-sources.md) fb33181f |
| Built-in timings | `odsy_timings.o` `.data`: `odsy_default_timing1` 0x5f0, `default_1280x1024_72_timing` 0x260 | the 320-byte form with table pointers | [display README](../../devices/display/README.md) |
| Compositor formats and firmware | `usr/gfx/ucode/STINGRAY/` | `.mcs` FPGA images, `vfo`, `cmb` | [compositor-files.md](../firmware/compositor-files.md) fb33181f |

## Other things a driver supplies

- **Board bring-up words** (reset sequence, water marks, 0x7f0, block 0x054, the 12291-word load): [bringup-without-prom.md](../kernel/bringup-without-prom.md), [BUZZ.h](../../devices/buzz/BUZZ.h).
- **Text-port start-up stream** `buzz_init`, 16660 bytes, 4165 words, in `odsy_tport.o` `.data` +0 and in the PROM at flash 0xcac30: [firmware-images.md](../firmware/firmware-images.md).
- **Cursor tables** (512, 256 and 180 bytes from PROM flash 0x9c2f0, 0x9c4f0, 0x9c5f0): same page.
- **State a first context needs** and the context-switch protocol: [fresh-context.md](../../devices/buzz/fresh-context.md) 7588c27c, [partial-command-recovery.md](../kernel/partial-command-recovery.md).
- **Library tunables** read from the environment (`GL_ODY_*`): [libglcore-odyssey-reads.md](../opengl/libglcore-odyssey-reads.md). `GL_ODY_NULL_VTX_UCODE` and `GL_ODY_STANDARD_SELECTION` appear in the library's strings and in no page; the library is built with `-DENABLE_NULL_UCODE`. Not read: **unknown**; they select host-side behaviour, not an image the board needs.

## Gaps this index leaves

- **unknown.** Whether `buzz_xform.bin` of 6.5.30m or the array runs on a board that never ran the array first: no shipped path loads the file onto a reset board ([bringup-without-prom.md](../kernel/bringup-without-prom.md)).
- **established, effect unknown.** `gf_OdsyDownload` (IP30) loads only the length (+0) and pointer (+8) from the ioctl 0x6c block, so the disable flag `gfxinit` sets for `ODSY_DISABLE_UCODE_DOWNLOAD` is not read there; whether anything else honours it is unknown.
- **unknown.** Images 2790 to 2793 of `buzz_xform.bin`, and any 6.5.22 copy of the image, `.vfo` set or PROM ([questions/README.md](../../questions/README.md)).
