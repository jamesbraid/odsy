# A command cut short: what IRIX does at a context switch

Release IRIX 6.5.30m, IP30 `odyssey.a(odsy_ctxsw.o)` (disassembly in `ip30/disasm/odsy_ctxsw/`, offsets are `.text` offsets of the object). IP35 and the patch 4103 build have the same paths ([driver-functions.md](driver-functions.md)). Ratings follow [AGENTS.md](../../AGENTS.md): established, observed, software expectation, inferred, approximation, unknown. Written for a driver author who must survive a client that stops inside a multi-word command. No board is involved; what the board does is only what the kernel's code expects of it.

## Answer first

- **established.** IRIX never completes, pads or discards a half-sent command by itself. It asks the board to save the context ([the save request](#switch-out)); the board is expected to put the unfinished command into the saved record, and the kernel sends it back, as ordinary FIFO words, when the context next runs ([the replay](#switch-in-the-partial-command-replay)).
- **inferred.** So the board's front end keeps its partial-command state per context and exports it on a save. This corrects [interrupts-fifo-reset.md](../../devices/board/interrupts-fifo-reset.md) "A command cut short", which read the saved record as holding no operand count: the kernel replays a word count from record +188 and the words themselves.
- **unknown.** What the front end does with a cut command when no save is requested (a killed process, a reset). IRIX only kills the board's users and refuses work ([teardown](#teardown-and-kill-paths)).

## Words of the saved record that carry partial state

The record is the 16 KB node record at context +192 ([fresh-context.md](../../devices/buzz/fresh-context.md)). All offsets are bytes. **established** as reads in the named routine; "written by the board on a save" is **inferred**, since the kernel only reads them.

| Offset | Content as the kernel uses it | Reader |
|---|---|---|
| 128 | primitive word: type bits 3:0 (below 11 is an open primitive), counts bits 5:4 and 7:6, index fields 23:21, 15:14, 13:12, 11 | `gf_OdsyPcxSwap` 0x750, `odsyRestartContext` |
| 172 | words of an interrupted programmed-I/O pixel transfer already accepted | `odsyRestoreGfe`, `odsyRestorePIOPixel`, `odsyRestartContext` |
| 176, 180 | first two words of a partial command | `odsyRestartContext` 0x5300 |
| 184 | transfer-format word of that pixel transfer: bits 4:0 format, 8:5 type, bit 16 selects which header-size word to use | `odsyRestoreGfe` (sent as the operand of block 0x170, word `0x4570`), `odsyRestorePIOPixel` |
| 188 | count of partial words | `odsyRestartContext` |
| 4 to 124 | the rest of the partial words (the first is at +4 or the replay starts at +0, see below); nothing else reads this span | `odsyRestartContext` |
| 576, 592, 608, 624 with payloads at 2048, 2112, 2176, 2240 | four saved packets: header word, payload length in bits 13:10 (up to 15 words) | `odsyRestoreGfe` |
| 2300 | save-complete word | `gf_OdsyPcxSwap`, `gfP_OdsySaveHwShadow` |

- **inferred.** The partial words fit in 124 bytes (31 words) because +128 follows; the replay checks no bound on +188.
- **inferred, weak.** +172, +184 and the saved packets describe an interrupted host-fed pixel transfer (the `0x4570` / `0x71` pair that PIO image senders use, [rectangle-write.md](../../devices/buzz/rectangle-write.md)); the partial command is the burst that transfer was inside. The replay sends the same bare `0x71` (see below). Nothing in the kernel names the contents.

## Switch-out

`gf_OdsyPcxSwap` (0x458, 1536 bytes), with an outgoing context:

1. **established.** Zero the outgoing record's word +2300, store the save doorbell doubleword (7 << 40 | slot << 16 | 1; the slot word is read at 0x4d4, default 127, and which context it belongs to is not settled from this object) at board +0x118000, arm a 1500-tick `timeout(odsy_ctxsw_timeout)`, then poll +2300 in 1 microsecond steps until nonzero or the board's teardown word (+816) is set (0x73c to 0x9a8). A set teardown word detaches from flow control and returns -1 with the board untouched.
2. **established.** After the save completes (0x750): if the outgoing primitive type (record +128 bits 3:0) is below 11, send `0x00010444` and `0`. Then send `0x00010443` with `250`, `0x00010046` twice, and block 0x050 as `0x00010850` with `0x0007f00f` and `0`: select slot 127 ("no context"), type 15. This is the only thing the kernel sends to take a context off the board; nothing is sent to terminate a command.
3. **established.** If the outgoing context has a hardware state and a nonzero slot, call `odsyDownloadUcode(board, w, w, 1, ...)` with `w` the word at hardware state +11064: it rewrites one instruction RAM record from the kernel shadow (the library's per-program patch record, [array-or-image.md](../ucode/array-or-image.md) "Overlays"). A nonzero return logs "odsyPcxSwap: dirty fetchcond addr is invalid" (severity 4) and signals the current process with 9 (0xa2c).

## Switch-in: the partial-command replay

`gf_OdsyPcxSwap` calls, in this order, `odsyRestoreXform`, `odsyRestoreRaster`, `odsyRestoreGfe`, `odsyRestartContext` (0x90c), when the incoming node is new (+564 nonzero is "nothing to restore", [fresh-context.md](../../devices/buzz/fresh-context.md)) or the board's current slot is 127 or 0 (0x5f8 to 0x6b8); otherwise only the select sequence. **established.**

`odsyRestartContext` (0x4c34, 2884 bytes) sends the open primitive first (type and select words, then the vertex walkers: [driver-functions.md](driver-functions.md)) and the partial command last (0x5300 to 0x5438). **established** as stores; word order inside a doubleword store (high word first) is **inferred**, as for every doubleword the kernel sends ([BUZZ.h](../../devices/buzz/BUZZ.h)).

Let w0 = +176, w1 = +180, n = +188, and c = n - 1 (0 if n is 0).

- **w1 = 0, established.** Send register 0x34's index word (`0x34008000 | enc(H[9900])`), then n words from record +0 (w0 is not sent in this form) in doublewords (earlier word in the high half), a last odd word as a single store.
- **w1 != 0, c even, established.** Send `0x00005c70`, w1, w0, five zeros (one doubleword with 0x5c70 over w1, one with w0 over 0, two zero doublewords), the 0x34 index word, then c words from +4.
- **w1 != 0, c odd, established.** Send `0x00000071`, `0x00005c70`, w1, w0, four zeros, then a doubleword of 0 over the word at +4, the 0x34 index word, then c words from +8. Word totals: 1 + n for w1 = 0; 9 + c for c even; 11 + c for c odd, so only the odd form is a whole number of doublewords.
- **inferred.** `0x5c70` read as the class-1 layout of [BUZZ.h](../../devices/buzz/BUZZ.h) is block 0x070, COUNT 7, bit 14 set: seven operands, which are exactly w1, w0 and five zeros. So the replay is one seven-operand block that reloads the front end's partial-command registers, followed by the raw remaining words that finish the command. The bare `0x71` is the same unnamed class-0 word the PIO pixel path sends after `0x4570`. What block 0x070 and word 0x71 do on the board: **unknown** (a text search of the committed kernel, libGLcore and X module disassembly finds no other load of `0x5c70` as a constant, only address displacements; the bare `0x71` is sent by the PIO pixel senders).
- **established.** The routine begins with a discarded 64-bit read of the uncached address 0xffffffffaff00080 and ends without any completion check.

`odsyRestoreGfe` (0x41c4) replays the pixel-transfer side first: `0x14400` / `0` / `0x14001`, then class-0 `0x740` = 491 and `0xf41` with +172, 0, 0 (three consecutive entries of the unnamed memory behind ids 0x340/0x341, [buzz/README.md](../../devices/buzz/README.md) section 4), block 0x170 with +184, block 0x0b0 (word `0x4b0`) with hardware state +7052, and, when the slot changes, the four saved packets from +576, +592, +608, +624 with their payloads. **established** as stores.

`odsyRestorePIOPixel` (0x4780) turns +172 and +184 into a row and column: bytes per pixel from two tables, minus the header size, divided by the transfer width; a width, height or pixel size out of range logs at severity 4 and returns without restart. **established** from the code; the result words go to `odsyRestartContext`'s stack and the rectangle path.

## Teardown and kill paths

- **established.** `odsy_ctxsw_timeout` (0x0): logs "CTXSW timeout" at severity 1 and, because `odsy_actually_timeout` is 1 in `.sdata`, calls `odsy_teardown` (a zero value would re-arm the 1500-tick timer instead). `odsy_glget_timeout` (0x5c) is the same for glGet. `odsy_teardown` kills every graphics process on the board with signal 9 and every entry point then refuses work ([kernel.md](kernel.md), [interrupts-fifo-reset.md](../../devices/board/interrupts-fifo-reset.md)).
- **established.** A swap that finds the teardown word set at entry logs "gfx ctxsw aborted due to abnormal teardown" and returns -1 (0xa10); the save path logs "gfx hw pushback aborted due to abnormal teardown". No word is sent to the board in either case.
- **established** ([interrupts-fifo-reset.md](../../devices/board/interrupts-fifo-reset.md)). `gf_OdsySuspend`, `gf_OdsyResume`, `gf_OdsyReleaseGfxSema` and `gf_OdsyExit` store nothing to either FIFO window themselves. Process exit takes the board semaphore, waits for the busy word, finishes DMA and unmaps; whether the memory-manager callees send a DMA command behind a cut one is unknown there.
- **established.** IRIX has no flush, drain or "discard partial" sequence for a command in flight; the settle words (`0x10443`, `0x10046`) the kernel sends in the swap are the same ones every other path uses, and they are sent after the save, behind whatever the board kept.

## What a driver can take from this

- **inferred.** A context switch is safe at any word boundary on IRIX only because the save request makes the board export the cut command. A driver that never saves a context needs no replay, but must then never let two clients' words interleave.
- **inferred.** For a crash or kill with no save, IRIX's answer is a board reset after the manager exits ([interrupts-fifo-reset.md](../../devices/board/interrupts-fifo-reset.md), "Taking the board back"). Do not pad: the 0x5c70 block shows the front end has dedicated state for a command in progress, and its reset behaviour is not known.

## Unknown, and what would settle it

- The front end's behaviour on a cut command with no save, and whether a save mid-command always fills +176 to +188: a trace of the board, or the front end's description. No document held here has it.
- The meaning of block 0x070, word 0x71, and record +184 beyond the PIO pixel format: the same trace, or the senders of block 0x070 in a release not yet read (no 6.5.8 to 6.5.14 library is in `root/`, [questions/README.md](../../questions/README.md)).
- Whether any bound on +188 exists in hardware: the kernel never checks it.
- Which count +188 holds: for the same n the even form replays n + 1 command words (w0, w1, n - 1 from +4) and the odd form n + 2 (w0, w1, the word at +4, n - 1 from +8). The code does not say which is meant; the board's save format would.
