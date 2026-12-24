# OpenGL core and X module notes

Companion to `software/opengl/include/glcore_odsy.h` and the Odyssey kernel driver header 2. Labels follow [AGENTS.md](../../AGENTS.md): established, inferred, unknown. IRIX 6.5.30m, IP30 V12. Disassembly of `software/xsgi/odyssey.so` is `software/xsgi/asm/odyssey/odsy/odsy.s` (functions below by name; the line numbers are for that file); libGLcore is `software/opengl/asm/ODYSSEY/`. Words are written one 32-bit store at a time through a pointer the X module keeps in the screen record (every `sw ..., 0($s0)` below goes to the command FIFO window, `BUZZ.h` section 1).

## X server 2D drawing paths (odyssey.so)

The X module draws 2D by sending the same class-1 command words as the GL driver (`BUZZ.h` sections 1 and 2): it does not use a separate 2D engine path. Each routine below keeps a "settle needed" flag at gfx-context +7352 and a second flag at +7036; after a drawing sequence the first is set to 1 and, when +7036 is nonzero, the routine sends the settle group of `BUZZ.h` (`0x10443`, operand 250, two `0x10046`). **established** as the code pattern in every function listed here.

### State sent before any draw

- **established.** Sync pattern at the start of `odsyCopyRectBody` and of the fill and glyph routines: `0x10443` with operand 250, two `0x10046`, `0x10019` (flush), then `0x10443` with operand 150 and four `0x10046` (`odsyCopyRectBody`, line 113345 on). Those are the wait, pad and flush words of `BUZZ.h` (`BUZZ_REG_WAIT`, `BUZZ_REG_PAD`, `BUZZ_REG_FLUSH`).
- **established.** Window descriptor, block 0x04b (`0x1204b` or `0x204b`, COUNT 8, eight operands from context +11072 to +11100). `odsyDrawSolidRectsSingleBuffer` refreshes it only when the window's cached values (halfwords at window-record +96 to +114) changed: word 0 = (a halfword at +96) << 12 | (a halfword at +98 & 0xfff); word 1 = (halfword at +100 minus 1) << 12 | (halfword at +102 minus 1) & 0xfff; words 2 to 7 alternate 0x00ffffff and 0. **inferred**: a window rectangle (origin and last pixel, 12 bits each) followed by three mask pairs; the kernel's `odsyRestoreRaster` also replays block 0x04b with eight operands (`buzz/README.md` section 4), which fits state that belongs to the context. The mask pairs' meaning: **unknown**.
- **established.** Block 0x022 (`0x10422`, one operand built from the GC state and the window by shifting fields, for example bit 18 and bits 12:10) and block 0x017 (`0x11017`, four operands copied from context +6948 to +6960) are sent when the GC or clip changes. `odsyValidateClip` in the kernel is the other writer of that family. Field meanings: **unknown**.
- **established.** Block 0x024 (`0x10424`): operand from context +11112, 12 by default or the value the GC selects (`odsy_kern.h` `TP_CTX_WORDS` comment records the same slot for the textport).
- **established.** Colour. Two forms, chosen by the visual's class:
  - Colour index: `0xce80cc08` (Color3 on slot 0xce) with three zero operands, then `0xc580c406` (Index, integer) with the pixel value.
  - RGB: `0xc580cc09` (Color3, unsigned short) with three operand words that the code builds from the 32-bit pixel by field shifts and masks (`odsyPolyFillRectSolid`, line 10749 on; the 12-bit variants use `0xc580cc08` and shifts of 4).
  Before the first colour word of a form the code writes the sequencer registers `0x22008001` and `0x23008003` for the index form, `0x22008000` and `0x23008002` for the RGB form, and caches the pair in context +9828 and +9832 so it only writes on a change. **established.** `ucode/buzz_isa.md` records registers 0x22 and 0x23; this pairs them with the colour form (index 1 and 3, RGB 0 and 2). **inferred**: they select the colour mode the transform program runs in (index against RGB), because the kernel's textport sets 1 and 3 (it draws with colour indices) and the GL default is 0 and 2 (`__glOdysseyInitDefaultValues`).

### Rectangle fill (`odsyDrawSolidRectsSingleBuffer`, `odsyPolyFillRectSolid`)

- `odsyPolyFillRectSolid` (`usr/lib/X11/dyDDX/odyssey.so`, 0x1576270, 8536 bytes): **established.** The complete N32 body clears the board-state pending word at +0x1cb8 (`sw` at 0x15763f0), selects the colour-mode word from the visual and cached mode (`sw` at 0x15764a4 and the later mode stores at 0x1576508), then emits the settle groups through the FIFO pointer loaded from the board record (`sw` at 0x1576404, 0x1576410, 0x157641c, 0x1576424 and 0x1576430). It refreshes the window descriptor only when the cached descriptor word at +0x2b68 differs (comparison at 0x15763e8), sends the descriptor and drawable state, and loops over the rectangle array using the four halfwords at each 8-byte record. Each rectangle is emitted as four integer Vertex2 records and the routine closes the primitive before the pending flag is set for the caller's later settle path. The body was read from the exact `usr/lib/X11/dyDDX/odyssey.so` image at 0x1576270 through 0x15783d7; the command words and operand order agree with the shared rectangle sequence below.

- After the state above the routine sends `0x00014400` (primitive begin) with one operand, then four vertex words per rectangle and `0x00014001` (primitive end). A vertex is `0x8080c800` (Vertex2, integer) followed by x and y. For a rectangle read from an array of four 16-bit values (x1, y1, x2, y2) the four vertices are (x1, y1), (x1, y2), (x2, y2), (x2, y1) (`odsyDrawSolidRectsSingleBuffer`, line 12199 on: the loop body at label `.L01581710` loads the halfwords at +0, +2, +4, +6 of each 8-byte entry and stores them in that order). All rectangles of a call share one begin and end. The begin operand is register `t9`, and every path into the store (the driver module line 12207) last sets it with `li t9,7` (lines 11728, 12007, 12039 and 12386; the only call in between, at line 12028, comes before the last of these). So the operand is 7, the same as the glyph quads below.
- **inferred.** The board draws each four-vertex group as one quad and the fill is a solid-colour quad, because the same begin, vertex and end family draws GL quads in libGLcore; no 2D-specific word occurs.

### Rectangle copy (`odsyCopyRectBody`)

- **established.** `odsyCopyRectBody(ctx, srcrect, desc, ...)` takes a seven- or eight-word descriptor (a copy of the caller's block at argument +0 to +28) and a source and destination rectangle (four 16-bit values each). After sync it sends block 0x258 (`0x10658`; the id field of that word is 0x258, not 0x058) with operand 0x00120000, block 0x053 (`0x11453`) with five operands from context +6964 to +6980, and then one of two paths chosen by bit 27 of descriptor word 7:
  - bit 27 set: `0x00014400` with operand 10, a ten-operand state word `0xcf80a92f` (ten floats: four from context +6988 to +7000, then the source rectangle corners converted to float, two zeros, with the corners swapped in x or y by bits 31 and 30 of descriptor word 7 for a flipped copy), a Vertex2 word `0x8080c800` with operands 0, 0, then a class-0 write `0x00002031` (id 0x031, COUNT 8) with eight operands, then `0x00014001`;
  - bit 27 clear: only the class-0 write `0x00002031` with the eight operands.
  The eight operands are the descriptor's eight words, with word 1 merged with the source point (x low 16 bits, y high 16), word 3 with the width (low 16) and height (high 16), and word 6 with the destination point.
- **inferred.** The eight-word class-0 write is a pixel-copy command (source and destination points, size, plus caller flags) that the board executes itself; the primitive path with `0xcf80a92f` handles copies that need the transform engine (flipped or scaled). Reason: the second path has no vertices at all. Why 0x031 is also an id of the post-filter 4-set (`BUZZ.h`): **unknown**, since the class-0 and class-1 id spaces may differ.

### Text (`odsyPolyGlyphBlt` family, TE6, TE8 and TE9 variants)

- **established.** The terminal-emulator glyph routines (`odsyPolyGlyphBltTE8`, line 22493 on) send block 0x03f (`0x1043f`) with context +128 (5 for TE8), then 0x04e and 0x04f (`0x13c4e`, `0x13c4f`, COUNT 15, so 16 operands each) with 32 words read from a 128-byte staging buffer, then block 0x04b (above), and draw each glyph cell as a quad: `0x00014400` with operand 7, four `0x8080c800` vertices, `0x00014001`.
- libGLcore sends the same blocks for the polygon stipple (`LoadAndSendStippledQuads` and `DrawBitmapUsingPolyStipple`, the bitmap module, and `PopAttributes`, the attribute module, which writes `0x13c4e` and `0x13c4f` from context +31608 on).
- **inferred.** Blocks 0x04e and 0x04f hold a 32 x 32 one-bit pattern (the first 16 and last 16 rows, 32 words in all) used as a polygon stipple, and a glyph is drawn by loading its bitmap as the stipple and sending a stippled quad. Support: the 32-word total, the `odsyPolyFillRectStippled32x32` and `DrawBitmapUsingPolyStipple` names, and `odsy_kernel` replaying 0x04e and 0x04f as 16-operand state. Which pattern bit is which pixel: bit order **inferred**, row order **established** as stream order, origin **unknown**; the derivation follows.
- **Stipple bit and row order (6.5.30m N32 `LoadAndSendStippledQuads`, 0xd95f560, read in full, and `__glOdysseyConvertStipple`, 0xd95d580).** Each row of the 32 words is built from the bitmap row's bytes copied in memory order into a zeroed word, so byte 0 is the most significant byte; a partial cell (fewer than 32 pixels across) fills the high bytes and leaves the rest zero. The first byte's top bit is the leftmost pixel of a GL bitmap, and the quad that carries the cell starts at the cell's left edge, so the library expects bit 31 of each word to be the leftmost pixel of the 32-pixel row and bit 0 the rightmost. **inferred:** the library would otherwise swap bits, and it does not. Row 0 of the cell (the bottom row of a GL bitmap, and GL stipple row 0) goes to the last operand of block 0x04f (+0x7bf4) and row 31 to the first operand of block 0x04e, so the operands run from the top row to the bottom; a cell shorter than 32 rows fills the last operands and leaves the earlier ones as they were (no clearing between cells). **established** for the stream order. **Origin: unknown.** Cells are drawn at the raster position plus multiples of 32, never at a multiple of 32 on screen, and the library never shifts the pattern, so the board must anchor the pattern at the primitive's corner in that mode; the bitmap path sets the low five bits of block 0x03f's word to 4 and restores the saved word afterwards, and the terminal-emulator glyph routine sends 5 in that block, so those bits may choose the anchor, but nothing states it. Whether the ordinary GL polygon stipple (window-anchored in GL) uses a different value in those bits: not read. **What would settle it:** the default value of that field in the context after `__glOdysseyInitDefaultValues` compared with the bitmap path's 4, and a board capture of one stippled quad at a known screen position.
- **unknown.** The other glyph variants (`odsyImageGlyphBlt`, opaque text), `odsyDrawMonoImage` and the image paths (`odsyDrawImage`, `odsyReadImage`) were not read here.

## Private ioctl numbers

**established.** The kernel's private-ioctl entry `gf_OdsyPrivate` (`odsy.o`) accepts commands whose upper 16 bits are 0x6f64 and whose low bits are below 53, and calls the function in a 53-entry table (the `odsy.o` `.data` relocations at table offset 0xe0 on, one pointer per number). The table, by command number `0x6f640000 + n`:

| n | Function | n | Function | Grade |
|---|---|---|---|---|
| 0 | `gfP_OdsyMMattach` | 26 | `gfP_OdsyBRDMGRsetColors` | established |
| 1 to 4 | `MMalloc`, `MMdealloc`, `MMmakeResident`, `MMquery` | 27 | `BRDMGRconfigFb` | established |
| 6 | `MMxfr` | 28 | `BRDMGRcursor` (`display/README.md`) | established |
| 7 | `gfP_OdsyGLGet` | 29, 30 | `BRDMGRsetDpyMode`, `BRDMGRsetBlanking` | established |
| 8 | `gfP_OdsyMakeCurrent` | 31, 32 | `BRDMGRloadTimingTable`, `BRDMGRVTGcontrol` | established |
| 9 | `gfP_OdsySetDrawBuffer` | 33 | `BRDMGRi2ccmd` | established |
| 10, 11 | `MMdebug`, `MMwaitXfr` | 35 | `BRDMGRSetDACGain` | established |
| 12 | `gfP_OdsySaveHwShadow` | 36, 37 | `LoadCompositorTiming`, `CompositorRegAccess` | established |
| 13, 14 | `SetClipMask`, `ClearBuffer` | 38, 39 | `I2CPassthrough`, `SetNicinfo` | established |
| 15 | `GetDrawableGeometry` | 42, 43 | `PbufAssoc`, `PbufDeassoc` | established |
| 16 to 24 | `HPgetTopology`, `HPgetConfig`, `HPconfig`, `HPdestroyConfig`, `HPbind`, `HPunbind`, `HPqueryAttrib`, `HPqueryBestAttrib`, `HPsetAttrib` | 46 to 50 | `DIAGdma`, `DIAGallocScanbuf`, `DIAGfreeScanbuf`, `DIAGgetShadowPtrs`, `DIAGreleaseShadowPtrs` | established |
| 5, 25, 34, 40, 41, 44, 45 | `gfP_OdsyInvalidIoctl` | 51, 52 | `PerfStat`, `DIAGreset` | established |

Numbers 8, 9 and 12 match what libGLcore sends (`0x6f640008`, `0x6f640009`, `0x6f64000c`, the Odyssey GL driver native context source unit). **established** by the table relocations; what the argument layouts of most entries hold: **unknown** here.

## Make-current and lose-current

Sources: `MakeCurrentRead`, `MakeCurrent` and `LoseCurrent` in `software/opengl/decomp/ODYSSEY/ody_context.c` (and `.s`), `__glOdysseyDriverMakeCurrent` and `__glOdysseySetDrawbuf` in the Odyssey GL driver native context source unit, kernel `gfP_OdsyMakeCurrent` and `gfP_OdsySetDrawBuffer` (`odsy_drawable.o`). IP30, N32 libGLcore.

### libGLcore side

- **established.** `MakeCurrent` does host-side work first (context validation, the dispatch-table copies, `__glMakeCurrentBuffers`, window size, colour scales and the shadow-register copies the decompiler shows as 64-byte block copies of a 236-doubleword (1888-byte) region) and only then touches the board: `__glOdysseyDriverMakeCurrent(ctx)` issues ioctl `0x6f640008` (`gfP_OdsyMakeCurrent`) with two flag words (0x2 when the buffer count is positive, 0x4 when double buffering is off, one word for each of the two buffer classes the context holds); on success the reply fills context words at +0x16d40 to +0x16db4 (two drawable descriptors with up to four entries each, chosen by a mode field of the reply) and +0x16d54 to +0x16d64. It then describes the window with `__glOdysseyImageDescribeWindow` twice (draw and read), builds four descriptor words at context +0x969c to +0x96a8, and writes one block to the FIFO. A failed ioctl is reported through a second call and make-current returns 0.
- **established.** The descriptor words (decompiled expressions in `MakeCurrent`): word at +0x96a0 takes its low 12 bits from the reply word at +0x16d4c; +0x969c and +0x96a8 take their low 29 bits from the replies +0x16d40 and +0x16d44 and keep their top three bits; +0x96a4 takes bit 21 from the reply +0x16d50, bits 15:13 from the described window's field at +0x11dc0, bits 12:10 from +0x11dc4, bit 19 set when the format code at +0x11dcc is 0x10 or 0x11, bit 22 set when +0x11dc4 equals 3, and bits 6:4 from `__glOdysseyImageCalcFieldFormat`. The meanings of the individual fields: **unknown**.
- **established.** FIFO sequence after the descriptors, identical to `__glOdysseySetDrawbuf` (which sends it after ioctl `0x6f640009`): the sync group `0x10443` 250, `0x10046` x2, `0x10019`; `0x10443` 150, `0x10046` x4; `0x10443` 250, `0x10046` x2; then, when bit 27 of +0x96a4 is clear, the state word `0x90008116`, otherwise block 0x041 (`0x10841`, two zero operands), block 0x04b with the reset form `0, 0xffffff, 0, 0, 0, 0, 0, 0` (the window descriptor of the X module section, reset) and block 0x040 (`0x10840`, two zero operands); then block 0x017 (`0x11017`) with the four words at +0x969c, +0x96a0, +0x96a4, +0x96a8; then the same two sync groups. **inferred** that block 0x017 is the drawable (framebuffer) descriptor: the X module also sends it with four context words (`odsyPolyFillRectSolid`, context +6948 to +6960) and `odsyRestoreRaster` replays it with four operands. Its fields: **unknown**.
- **established.** `LoseCurrent` is host-side only (and only when a context field at +3204 equals 7168; what that field is: **unknown**): it calls `__glLoseCurrentBuffers`, copies a 236-doubleword (1888-byte) region from the record at context +6132 to context +8032, and, when the word at +4988 is nonzero, copies four words from fixed addresses 0x1028 to 0x1034 of the process data area (the same four that `MakeCurrent` fills from context +0x13bc to +0x13c8) to context +5052 to +5064. It sends nothing to the board and issues no ioctl. The saved hardware state is therefore read back by the kernel's save request on the next switch (`buzz/README.md` section 4), not by `LoseCurrent`.

### Kernel side (`gfP_OdsyMakeCurrent`)

- **established.** The handler copies 80 bytes in from the caller (two 40-byte descriptors, one per buffer class: the first word of each is the flag word above), validates the caller with `RRM_CheckValidFault`, increments a per-process counter at +80 of the process record, and if the process is not attached to flow control attaches it (`gfx_flow_attach_me`, then writes the board's flow-config register 0x1074 with the credit target number in bits 16:12 and clears 0x107c; see `buzz/README.md` section 1). It then unbinds and binds both drawable classes (`odsyUnbindDrawable` and `odsyBindDrawable` for classes 1 and 2 with each descriptor's flag word), copies the two binding records (below) into the reply, calls `odsyClipPush`, decrements the counter and copies 80 bytes out. When the process was already attached it skips the flow-control attach; when the drawable pointer is missing it logs and returns 1.
- **established.** The 80-byte argument is two 40-byte halves. Going in, the kernel reads only the first word of each half (offset 0 for class 1, offset 40 for class 2) and passes it to `odsyBindDrawable`. Coming out, each half is a copy of bytes 8 to 47 of that class's binding record (below): class 1 from per-process record offsets 472-511, class 2 from 520-559 (five doubleword loads each after the second bind call, `gfP_OdsyMakeCurrent`, `odsy_drawable.o` .text 0xa2c-0xd1f). The reply therefore starts with the flag word the caller sent.
- **inferred.** Class 1 is the draw drawable and class 2 the read drawable. `gf_OdsyValidateClip` builds the clip rectangles from class 1 only (the drawable at offset 120 of the resource node), and libGLcore builds the two flag words from two separate buffer configurations (context +0xc94/+0xce4 for class 1, +0xd34/+0xd84 for class 2).

### Drawable binding (`odsyBindDrawable`, `odsyUnbindDrawable`)

Source: IP30 `odsy_drawable.o`: `odsyBindDrawable` .text 0x138-0x3eb, `odsyUnbindDrawable` 0x3ec-0x53b, `gfP_OdsyPbufAssoc` 0xd20-0xee3. Also `odsy_mm_obj_new` (.text 0x2bc4-0x2e8b) and `odsy_mm_commit` (0x55a0-0x579b) in `odsy_pmm.o`. Below, *R* is the per-process record the make-current handler works on (offset 112 of the resource node; *R* + 224 points back to the node).

- **established.** `odsyBindDrawable(board, R, class, flags)` makes no PIO store and sends no FIFO word. It fills a 48-byte binding record at *R* + 464 (class 1) or *R* + 512 (class 2), and patches one word of *R*:

| Record offset | Content | Grade |
|---|---|---|
| 0 | state bits: bit 0 set on entry; bit 2 set when the drawable id was found in the board's drawable hash; bit 1 set when the bind completed. All three are cleared when the id is 0 | established |
| 4 | drawable id, word 100 of the resource node's drawable object (node offset 120 for class 1, 128 for class 2). The hash index is `((id >> 16) \| (id & 0xffff)) mod 13`, over the table at board record +0x8658 | established |
| 8 | the caller's flag word | established |
| 12 | first buffer: word 56 of a memory object | established |
| 16 | second buffer: word 56 of another memory object, or 0 | established |
| 20-35 | four more buffer words (word 56 of each), or 0 | established |
| 36 | not written by any IP30 kernel object (no store to *R* + 500 or *R* + 548) | established |
| 40 | halfword 44 of the first buffer's memory object | established |
| 42 | byte 17 of the first buffer's memory object | established |
| 43 | always written 0 | established |
| 44, 45 | bytes 19 and 17 of the first extra buffer's object (two-buffer path only) | established |

- **established.** The drawable found in the hash points, at its offset 24, to a buffer-set object. `gfP_OdsyPbufAssoc` attaches it (8-byte argument: drawable id, then a context-set id looked up with `OdsyLookupCSetId`). When flag bit 1 is set, the record takes its first buffer from the set's entry at offset 24 and zeroes the second buffer and the four extras. When the bit is clear, the first buffer comes from entry 16, the second from entry 32 and the extras from entries 40-64. Bind also takes a reference on the drawable (its word 32). `odsyUnbindDrawable` drops the reference, removes the drawable from the hash and frees it when the count reaches zero, and clears the record's bits 1:0 and id.
- **established.** Bind copies the first buffer word's low 31 bits into *R* + 140 (class 1) or *R* + 144 (class 2), keeping bit 31 of the old value.
- **established.** A buffer word is a board-memory location. `odsy_mm_commit` stores word 56 of a memory object as the first word of its allocated extent shifted left by 5. `odsy_mm_obj_new` copies the allocation description of the `MMalloc` call (private ioctl argument sizes, below) into the object, so halfword 44 is the description's width in 16-texel tiles and byte 17 its element-size byte.
- **libGLcore.** `__glOdysseyDriverMakeCurrent` (the host-context module, N32 0x0d9d9d50-0x0d9d9fac) reads these reply offsets within each 40-byte half, by its `lw`, `lhu` and `lbu` offsets: 4 and 8 (first and second buffer), 12-24 (the four extras), 32 (halfword, the tile width), bytes 34, 35 and 37, and byte 36 as the selector 0, 1 or 2 for how many extra descriptor sets it builds. It never reads offset 28. So the libGLcore descriptor words above take: context +0x969c and +0x96a8, the first and second buffer locations; +0x96a0, the tile width; +0x96a4 bit 21, reply byte 35, which is record byte 43 and so always 0 as shipped.
- **inferred.** Block 0x017 is the drawable's buffer descriptor: word 0 the draw buffer's location, word 1 its width in tiles, word 3 the second buffer's location, word 2 format and mode fields. Basis: the sources above. What the board does with each field: **unknown** (the swap-time capture in `display/README.md`).

### The clip push (`odsyClipPush`)

Source: IP30 `odsy_clip.o`, `odsyClipPush` .text 0x728-0xadb and `gf_OdsyValidateClip` 0x0-0x51f. **established** as the FIFO word order. Every store goes to board +0x110000 and is followed by `sync`:

1. The settle sequence of `BUZZ.h` section 5 (0x10443/250, 0x10046 x2, 0x10019, 0x10443/150, 0x10046 x4, 0x10443/250, 0x10046 x2).
2. `0x31008140`, `0x9000bda2`, `0x00010019`.
3. Block 0x041 (`0x10841`) with *R* + 108 and *R* + 112. `gf_OdsyValidateClip` fills their low 13 bits from the draw drawable's x and y (drawable offsets 104 and 108) and mirrors them into hardware-state offsets 11104 and 11108, the block 0x041 shadow of `buzz/README.md` section 8.
4. Block 0x040 (`0x10840`) with one doubleword: board record word +1496 high, *R* + 4 low. *R* + 4 bit 16 is set when the draw drawable's word at offset 144 is nonzero, and bits 15:0 are then built from its words at offsets 136 and 152; otherwise bit 16 is cleared.
5. Block 0x04b (`0x1204b`) with four doublewords from *R* + 8 to *R* + 39. They are four rectangles of two words each. The first word carries x0 in bits 23:12 and y0 in bits 11:0, the second x1 and y1, inclusive (origin plus size minus 1). The top byte of each word is kept. `gf_OdsyValidateClip` first resets all four to (1, 1)-(0, 0), an empty rectangle, and then fills them one of three ways. When drawable word 144 is nonzero, rectangle 0 is the drawable's extent (offsets 104-116: x, y, width, height) clamped to at least 0 and at most the screen size at offsets 32 and 36 of the structure at board record +2136. When it is zero, and word 140 is zero and the rectangle count (offset 120) is 1, rectangle 0 is the unclamped extent. Otherwise rectangles 0 to count - 2 come from the drawable's list (16-byte entries x, y, width, height at the pointer at offset 128), and the last entry's width and height go to *R* + 116 and *R* + 120 instead. The loop has no bound of its own, so a list of more than five entries would write past *R* + 39. **inferred** that the window system never hands the kernel more than five.
6. One word `0x31008000 | (v & 0x3ff) | ((v >> 10) << 23)`, where v is hardware-state word 9888 (the sequencer-register form of `ucode/buzz_isa.md`, register 0x31).
7. When bit 27 of hardware-state word 6956 is clear, the state word `0x90008116`. Otherwise block 0x041 with two zeros, block 0x04b in the reset form `0, 0xffffff, 0, 0, 0, 0, 0, 0`, and block 0x040 with two zeros. libGLcore makes the same choice at make-current (above).
8. The settle tail (0x10443/150, 0x10046 x4, 0x10443/250, 0x10046 x2).
9. Eight doubleword register writes in the wide form of `BUZZ.h` section 5 (register id high, value low): 0x608 from *R* + 140, 0x60a from *R* + 148, 0x609 from *R* + 144, 0x60b from *R* + 152, 0x60c from *R* + 156, 0x60d from *R* + 160, 0x60e from *R* + 164, 0x60f from *R* + 168. The ids are built as `193 << 35`, `773 << 33`, `1545 << 32`, `1547 << 32`, `387 << 34`, `1549 << 32`, `775 << 33` and `1551 << 32`.

- **established.** *R* + 140 and *R* + 144 are the class 1 and class 2 first-buffer locations from the bind. `odsyPushBufferSelect` sets their bit 31 when that class has no drawable object or the object's halfword 18 is zero. *R* + 148 and *R* + 152 are written by `gf_OdsyValidateClip` as `(x & 0xffff) | (y << 16)` from words 8 and 12 of the draw and read drawables' geometry (drawable offset 96 on). *R* + 156 to *R* + 168 have no store in any IP30 `odsy*.o`: the search covered every word and doubleword store at those offsets.
- **inferred.** Registers 0x608 and 0x609 select the draw and read buffers and 0x60a and 0x60b give their window origins. 0x60c-0x60f are sent with whatever the record holds there, which no kernel code sets. Basis: the sources above. What the board does with them: **unknown**, and the same swap-time FIFO capture in `display/README.md` would show the values sent.
- **established.** `odsyPushBufferSelect` (`odsy_drawable.o` .text 0x744-0xa2b) is called by `gfP_OdsySetDrawBuffer` with the 4-byte draw-buffer mask the caller sends (stored at *R* + 568). It computes a 4-bit buffer select from the mask, stores it with four context words into shadow memory, sends the settle sequence, block 0x024 (`0x10424`) with the select, the settle sequence again, and then only the 0x608 and 0x609 writes. The select is the mask unchanged when there is no draw drawable object or its halfword 18 is zero. When that halfword is nonzero, the two bit pairs are exchanged (select bits 1:0 from mask bits 3:2, bits 3:2 from mask bits 1:0). When the draw object's word 32 has any of bits 13:10 set, the select is 12 if any mask bit is set and 0 otherwise.

## Sender catalogue, image paths, ioctl argument sizes and texture memory

IRIX 6.5.30m, IP30, N32 libGLcore and `odyssey.so`. Labels as above.

### Which libGLcore file sends which block

**established** for constant forms only: every `lui`/`ori` class-1 word (`BUZZ.h` section 1) in `software/opengl/asm/ODYSSEY/*.s`, kept when its id and count match a block the kernel replays or one of the table ranges (`buzz/README.md` section 8), with words that are context offsets or address constants removed by hand (the words 0x1201c and 0x13420 of the accumulation and texture code are offsets, not commands; words with bit 14 set other than the primitive begin and end are offsets too). Words built by shifts and masks, such as the level descriptor ids 0x280 + i or the table ids 0x200 + i, show only as their base form. The per-vertex and attribute words are catalogued in `buzz/README.md` section 2.

| File | Blocks sent | Grade |
|---|---|---|
| the Odyssey GL driver context assembly unit (`__glOdysseyValidateHardware`, make-current) | the full raster-state set: 0x004-0x007, 0x015, 0x01a, 0x01b, 0x01c, 0x01d, 0x01f, 0x021, 0x023, 0x03a, 0x03d, 0x03e, 0x047, 0x04a, 0x04c, 0x051, 0x052, 0x053, 0x056, 0x057, 0x013, 0x016, 0x017, 0x030-0x033, 0x03b, 0x028-0x02b, 0x038, the level descriptors, the five 256-word tables, the sync group | established (constant forms) |
| the Odyssey GL driver native context assembly unit (swap) | 0x017, 0x25a, sync group | established (constant forms) |
| the Odyssey GL driver texture assembly unit | sync group, level descriptor words, 0x14400 | established (constant forms) |
| the Odyssey GL driver bitmap assembly unit, the Odyssey GL driver attribute state assembly unit | stipple blocks 0x04e and 0x04f (and 0x04d), 0x01d, 0x03f, 0x004-0x005, 0x015, 0x056, 0x058, primitive begin and end | established (constant forms) |
| the Odyssey GL driver clear assembly unit, the Odyssey GL driver accumulation assembly unit, the Odyssey GL driver fragment assembly unit, the Odyssey GL driver lighting assembly unit, the Odyssey GL driver image chain assembly unit, the Odyssey GL driver image move assembly unit, the Odyssey GL driver pixmap object assembly unit, the Odyssey GL driver state query assembly unit | sync group with one or more of 0x007, 0x015, 0x01d, 0x01f, 0x020, 0x022, 0x041, 0x053, 0x000 (six operands), 0x25a and, in the image-move code, a word of the 0x280 + i level-descriptor form with i = 60 (`0x10ebc`) (image move and chain, lighting, fragment and the memory-object code) | established (constant forms) |
| the Odyssey GL driver display-list assembly unit, the Odyssey GL driver line drawing assembly unit, the Odyssey GL driver point drawing assembly unit, the Odyssey GL driver polygon drawing assembly unit, the Odyssey GL driver polygon clipping assembly unit, the Odyssey GL driver vertex assembly unit, the Odyssey GL driver primitive assembly unit | primitive begin and end (0x14400, 0x14001) around vertex words, sync group | established (constant forms) |
| the Odyssey GL driver clipping assembly unit | 0x044 | established (constant forms) |

This is the by-file view of the senders, grouped by function; the by-block view is the table in `buzz/README.md` section 8. Everything beyond this list is not a command word in libGLcore: **established** as a negative result of the scan above, **inferred** where a word is built at run time.

### The X module's image paths

**established** by reading the word families in `odsyDrawImageDMA`, `odsyDrawImagePIO`, `odsyReadImage`, `odsyReadDeepImage`, `odsyDrawSmallCI8Image`, `odsyDrawMonoImage`, `odsyDrawOpaqueMonoImage` and `odsyImageGlyphBlt` (`software/xsgi/asm/odyssey/odsy/odsy.s`):

- **State words.** All of the drawing image routines send the sync group and the window descriptor block 0x04b, then blocks 0x405 (the textport's raster mode, here one operand), 0x422, 0x053 (five operands, as in the rectangle copy) and register 0x29 (`0x29008000 | enc(n)`, the routine-entry register). They then send the colour as in the fill path (the index and RGB forms and the 0x22/0x23 pair), and block 0x023 (`0x11023`, four operands).
- **DMA draw (`odsyDrawImageDMA`)** sends those words and the pixel data goes by kernel DMA: the ioctl is `0x6f640006` (`gfP_OdsyMMxfr`, 80-byte argument both ways), which `odsyReadImage` and `odsyReadDeepImage` use for reads. The request layout is in `kernel/kernel.md` (the `MMxfr` request); for the libGLcore senders the direction is flag bit 0, which the kernel turns into bit 24 of the transfer header; the X module's flag values were not read.
- **PIO draw (`odsyDrawImagePIO`)** sends the state words, a ten-operand state word `0xcf80a92f` with a Vertex2 `0x8080c800` (the destination quad), a word `0x00004570` (bit 14 set, one operand, id field 0x170) with one operand taken from a shadow word, then the bare word 0x71, and then the pixels in chunks of up to 15 words, each chunk led by a word built at run time as `0x00014000 | (count << 10) | id` and followed by `count` pixel words stored one at a time. So bit 14 (`BUZZ_CMD_PRIM`) is also set on the leading word of a pixel-data chunk. The id field of that word is word 6 (offset 24) of a 68-byte per-visual format record (see below). The meaning of block 0x170 and of the bare word 0x71 is not named by any software: **unknown** (`questions/README.md`).
- **Per-visual pixel format records.** **established.** `odsyInit` allocates one 68-byte record per visual (screen private +76) and copies it, seventeen words at a time, from a static table in the module's `.sdata` at 0x017373e0 (53 entries, one per entry of `odsyVisuals` at 0x017345f8, same index). `odsyDrawImagePIO` picks the record of the drawable's visual. Word 6 is the chunk id: 0x10 for every 8-bit and 12-bit colour-index visual (entries 0-27), 0x11 for the 12-, 15- and 24-bit TrueColor and DirectColor visuals (28-43) and 0x12 for the 30-bit TrueColor visuals (44-52). The routine compares it with 16, 17, 18 and 20 to choose how many pixels go in one 32-bit word; 20 never occurs in the table (**unknown** which format it would be, no table entry or other writer uses it). Word 7 is 0, 1 or 2 by visual depth (8-bit, 12/15-bit, 24/30-bit: **inferred** log2 of the stored bytes per pixel). Word 1 is the offer flag word that `odsyInit` tests (bits 1:0 the frame-buffer depth configurations that offer the entry, bits 5:4 a variant restriction, bit 8 the 128 MB requirement; **established**, the rule and its results are in [display.md](../../devices/display/README.md), "Which visuals a board offers"). Word 3 is an index into the four-entry buffer-depth table {2, 4, 8, 16} at 0x01738228: 0 for visual entries 3 and 4, 2 for most, 3 for the entries offered only with the 16 configuration; the pixel-buffer allocator requests 2 shifted left by it as byte 1 of its description (`odsyAllocatePbuffer`, 0x166da08; a non-positive index gives 2), **established** as code and table values, and the module's unit for the table is a byte (**inferred**: bytes per pixel in board memory). Word 11 is split into bits 4:0 and 8:5 and becomes bits 4:0 and 8:5 of the 0x170 operand; the routine also sets operand bit 12 and bit 16, puts the pad count of the row's last word, `(4 - row end address) & 3`, into bits 18:17 of each row's operand (0x167ea10 to 0x167ea68; the count is computed at 0x167eb88 to 0x167eb9c for a row that starts mid-word and at 0x167ef3c to 0x167ef54 for an aligned one) and a pixel count into bits 23:20 (and 27:24 on the first operand); the chunk id goes only into the lead word of each data burst (0x14000, the count shifted left 10 and the id, 0x167e9d4 to 0x167e9ec). The public driver's operands fit this: `0x0f00104c` is the first form (format 0xc in bits 4:0, type 2 in bits 8:5, bit 12, count field 0xf in bits 27:24) and `0x0fd1104c` the row form (bit 16, count 0xd in bits 23:20, bits 18:17 zero for a word-aligned row), and its data lead `0x00014011 | count << 10` is the burst lead with id 0x11 (OpenBSD `sys/arch/sgi/xbow/odyssey.c` lines 868, 888 and 904 at the commit pinned in the `openbsd` submodule). Re-read by instruction 2026-11-21 (`odyssey.so` 0x167e5b4 to 0x167ee00): the two words are separate. The 0x4570 operand carries the pad count (0x167ea10 and 0x167ed1c shift the row-end pad `(4 - end address) & 3`, not the id, left by 17), a row count `n - (n >> 4)` shifted to bits 23:20 (0x167ea48, 0x167ed68) and, on the first operand, the same function of the burst size in bits 27:24; the data lead word carries the count in bits 13:10 and the id in its low bits (0x167e9d4 to 0x167e9e0, 0x167eac4 to 0x167ead8, 0x167edec to 0x167edf8). The format code (word 6) matters to the path in one way only: code 18 (0x12) stores 1 in -288(s8) (0x167f3d0) and every other value, 16, 17, 20 and any other, stores 0 (0x167e874, 0x167f230), and that value is the shift applied to the counts (0x167e8e4, 0x167ea14, 0x167ed28); there is no separate builder for a 24-bit TrueColor chunk (code 17 takes shift 0 and the same three builders). **established** as code. The public driver's constants fit: `0x0f00104c` and `0x0fd1104c` are operands, `0x00014011 | count << 10` a lead word. **established** as code and table values. **inferred**: block 0x170 sets the pixel-transfer format for the chunks that follow, and ids 0x10, 0x11 and 0x12 are three pixel-data ports for index, 8-bit-per-channel and 10-bit-per-channel pixels. The X module's 12- and 15-bit TrueColor visuals share id 0x11 with 24-bit, so the X server widens their pixels before the upload.
- **Lead word, row pad and client id.** Re-read in `odyssey.so` 6.5.30m and `Xsgi`: the lead word built from the count shifted left 10, the id and 0x14000 (0x167e9d4 to 0x167e9ec), the row-end pad `(4 - end) & 3` (0x167eb88 to 0x167eb9c, 0x167ef3c to 0x167ef54) shifted left 17 at 0x167ea10, the row count shifted left 20 at 0x167ea48, the `FakeClientID(0)` loop over 36-byte visual records (0x16c8240 to 0x16c8268) and the minimum id of 32 for client 0 (`Xsgi` 0x10069dc4) all hold (**established** as code).
- **Small CI8 images (`odsyDrawSmallCI8Image`)** use the fill path: primitive begin 0x14400, `0xce80cc08`, `0xc580c406` (index), Vertex2 words and end.
- **Mono and glyph images.** **established** by resolving the routines' indirect calls through the module's GOT (`gp` = 0x173a9c0): `odsyDrawMonoImage` and `odsyDrawOpaqueMonoImage` each make one call, to `odsyDrawMonoPixels` (0x1568230, the fill-path mono routine of `DISPLAY.h` section 3), after sending the window descriptor 0x04b. `odsyImageGlyphBlt` calls `odsyPolyFillRectSolid` (0x1576270, the solid fill of quads, `opengl/opengl.md` X module section) for the background box and `odsyDrawMonoPixels` for the glyph bits, plus two Xsgi entry points through stubs below the text start and two screen-procedure pointers (+68 of the font private). So every mono-image and glyph cell reaches the board as the fill path's stipple and quad words, with no image-specific command. The terminal-emulator variant `odsyImageGlyphBltTE8` sends the words of the polygon glyph path (blocks 0x03f, 0x04e and 0x04f, primitive begin 0x14400 with Vertex2 words and end 0x14001) plus blocks 0x022, 0x021 (`0x10c21`) and 0x004 and both colour forms; the begin operand is 7. **established**.

### Private ioctl argument sizes

**established** from the literal size in the `copyin` and `copyout` calls of each handler (`software/kernel/ip30/disasm`, IP30), bytes in and out; a blank means no copy, `var` means the size is a computed value:

| n | Handler | In | Out | Grade |
|---|---|---|---|---|
| 0 | `MMattach` | 72 | 72 | established |
| 1, 2 | `MMalloc`, `MMdealloc` | 72 | 72 | established |
| 3 | `MMmakeResident` | 8 | | established |
| 4 | `MMquery` | 40 | 40 | established |
| 6 | `MMxfr` | 80 | 80 | established |
| 7 | `GLGet` | 4 | | established |
| 8 | `MakeCurrent` | 80 | 80 | established |
| 9 | `SetDrawBuffer` | 4 | | established |
| 10, 11 | `MMdebug`, `MMwaitXfr` | 24, 8 | 4, | established |
| 12 | `SaveHwShadow` | | | established |
| 13 | `SetClipMask` | 16 | | established |
| 14 | `ClearBuffer` | 44 | | established |
| 15 | `GetDrawableGeometry` | | 16 | established |
| 16, 17 | `HPgetTopology`, `HPgetConfig` | , 524 | 388, 524 | established |
| 18 | `HPconfig` | 524 | 524 | established |
| 19, 20, 21 | `HPdestroyConfig`, `HPbind`, `HPunbind` | 4 each | | established |
| 22, 23, 24 | `HPqueryAttrib`, `HPqueryBestAttrib`, `HPsetAttrib` | 32 each (plus a variable tail) | 4, 4 (query) | established |
| 26 | `BRDMGRsetColors` | 16 (plus a variable tail) | | established |
| 27 | `BRDMGRconfigFb` | 52 | 52 | established |
| 28 | `BRDMGRcursor` | 40, 60, 512, 256 | | established |
| 29, 30 | `BRDMGRsetDpyMode`, `BRDMGRsetBlanking` | 8, 4 | | established |
| 31, 32 | `BRDMGRloadTimingTable`, `BRDMGRVTGcontrol` | 320, 8 | | established |
| 33 | `BRDMGRi2ccmd` | 48 | | established |
| 35 | `BRDMGRSetDACGain` | 4 | | established |
| 37 | `CompositorRegAccess` | 12 | 12 (twice) | established |
| 38, 39 | `I2CPassthrough`, `SetNicinfo` | 8, 80 | | established |
| 42, 43 | `PbufAssoc`, `PbufDeassoc` | 8, 8 | , 8 | established |
| 46 | `DIAGdma` | 48 | | established |
| 47, 48 | `DIAGallocScanbuf`, `DIAGfreeScanbuf` | 24, | 24, | established |
| 49 | `DIAGgetShadowPtrs` | 80 | 80 | established |
| 51 | `PerfStat` | 24 | 24 | established |

The generic resource-manager ioctls 1000 to 1025 take 4 to 64 bytes (`display/README.md`). Field layouts: most are **unknown** here; known layouts are in the sections of `display/README.md`, `kernel/kernel.md` and `buzz/README.md` that name each call (the cursor request, the timing structure, the performance-statistics argument, the DMA transfer and the swap request). For the memory-manager calls: `MMalloc` copies in 72 bytes and uses word 1 (a set id, -1 meaning none), a halfword at +8 below 16 (the slot in the group's table of 16 objects), bytes at +12 and +13, and words at +16, +20, +24, +28, +32 and +36 as the description it compares with an existing object of that type before creating one (`odsy_mm_obj_new`); **established**. The fields, **established** from the libGLcore sender `__glOdysseyCreatePMObj` (the Odyssey GL driver pixmap object assembly unit, N32 0x0d9c67f0-0x0d9c69ec), the kernel's `odsy_mm_obj_new` and the texture caller `AllocateGfxMemForTexture` (the Odyssey GL driver texture assembly unit, N32 0x0d9d03b0-0x0d9d089f):

| Offset | Going in | Coming out |
|---|---|---|
| 0 | -1 | |
| 4 | group (set) id, -1 for a new group | the group id assigned |
| 8 | halfword object type (the caller's fourth argument; 0 from every caller read) | |
| 12-51 | a 40-byte description, copied word for word from the caller | |
| 52 | 0 | flag word; bit 1 means the value at 56 is valid |
| 56 | | doubleword stored into the group's entry selected by the halfword at 64 |
| 64 | | halfword entry index |

`odsy_mm_obj_new` copies description bytes 0-3 into object bytes 16-19, words 4, 8 and 12 into object words 20, 24 and 28, words 16, 20 and 24 into 32, 36 and 40, word 28 into 44 and word 32 into 48. For a texture level, `AllocateGfxMemForTexture` fills the description as:

| Description offset | Texture value |
|---|---|
| byte 0 | 20 for the detail texture target (0x8095), 4 for every other target (`AllocateGfxMemForTexture`, source line 779: `(target != 0x8095) ? 4 : 0x14`; the kernel's `odsy_mm_reserve` takes 4 as image and 20 as detail) |
| byte 1 | element size, `2 << c` where c is the size code `CalcTexelSizes` returns |
| 4, 8, 12 | `(16 - b) & 15` for the border width b of each axis: the image's offset within its first 16-texel tile, 0 with no border |
| 16, 20, 24 | width, height and depth in texels, border included |
| 28 | width in 16-texel tiles: twice the border plus the interior width over 16 rounded up, then rounded up to even |
| 32 | tile count: the width in tiles times the height in tiles (computed the same way), scaled by a power of two from `__glOdysseyImageLogBase2` when the depth is 2 or more |

The colour-table caller (the Odyssey GL driver lookup-table assembly unit) sends byte 0 = 6, byte 1 = 8, width 256, height 16, depth 1. The accumulation caller (the Odyssey GL driver accumulation assembly unit) sends byte 0 = 6 and byte 1 = 8 with sizes from the window. **inferred** that byte 0 is a kind code the kernel uses to choose the free list (`odsy_mm_reserve_texture`, the detail and image texture lists).

### Texture level records and memory

**established** from `__glOdysseyTextureActivate` and `buzz/README.md` section 9: a texture object keeps a 16-word array of per-level memory values at object offset 1300 and a 68-byte record per level from offset 1364 (record offset 0 and 4 feed the level descriptor's top bits, record offset 28 holds the level's width in texels). Texture memory itself is allocated by `MMalloc` above (the kernel's memory manager keeps an object per texture level group), made resident by `MMmakeResident` and filled by `MMxfr` transfers.

**established**, the record's fields as `AllocateGfxMemForTexture` stores them (the Odyssey GL driver texture assembly unit, N32 0x0d9d03b0-0x0d9d089f, the stores at offsets 1364-1428 of the texture object plus 68 times the level):

| Record offset | Content | Grade |
|---|---|---|
| 0 | the board texture format chosen by `ChooseSuitableBuzzTexObjFormat` for the internal format | established |
| 4 | the element-size code from `CalcTexelSizes` (the `c` of the description above) | established |
| 8 | `CalcPixelModePixelFormat` of that code | established |
| 12 | width in 16-texel tiles (description word 28) | established |
| 16 | tile count (description word 32) | established |
| 20 | not stored here; the routine compares it across levels to find levels already in one group (the memory value of the per-level array) | established |
| 24 | the internal format argument | established |
| 28, 32, 36 | width, height and depth in texels | established |
| 40 | border width | established |
| 44-64 | six further words returned by `CalcTexelSizes` | established |

What the board makes of each format code is the hardware question; the codes and where they go are not.

### The 20-byte shadow descriptors

**established** from `__glOdyDecodeShadowFormat` (the Odyssey GL driver state query assembly unit, jump tables read from `libGLcore_n32.so`): word 0 bits 5:0 select one of 59 decode forms (a value of 59 or more raises GL error 1280; bits 28:24 give an element count in kind 46); words 1 to 3 (and 4 in kind 15) are either indices (times four) into the array of shadow words at hardware-state offset 3824, or raw values held in the descriptor, depending on the form. A second table by the same kind number gives the result type code passed to `__glConvertResult`: 4 for the float forms, 3 for integer forms, 1 for a single value. Each form builds up to four values in a local buffer and a count code, then converts to the caller's type. The forms, by kind:

| Kinds | Form (established as code) | Grade |
|---|---|---|
| 0, 2, 4, 6, 26, 27, 28 | return the descriptor's own three words as the values (type 4 for 0, 2 and 4, type 1 for 6, type 3 for 26 to 28) | established |
| 1, 3, 5, 7 | no value (count zero) | established |
| 8 | three floats from the shadow array at the indices in words 1 to 3, plus the constant 1.0 | established |
| 15 | four floats from the shadow array at the indices in words 1 to 4 | established |
| 14 | three floats held in the descriptor, plus 1.0 | established |
| 11, 18, 22 | signed integers to colour range for the first colour scale: each word becomes `(2 x + 1)` times the hardware-state float at offset 3552 | established |
| 12, 19, 23 | the same with the scale at offset 3560 | established |
| 13, 20, 24 | the same with the scale at offset 3568 (kind 20 also folds the constant pair 1.0 and 2.0) | established |
| 9, 17, 10, 16 | unsigned integers times the scale at 3560 (9, 16) or 3568 (10, 17) | established |
| 30, 38 | the descriptor's first value as an integer, then 0, 0 and 1 | established |
| 31, 39 | one float from the descriptor, then 0.0, 0.0 and 1.0 | established |
| 32, 40 | two integer words, then 0 and 1 | established |
| 33, 41 | two floats, then 0.0 and 1.0 | established |
| 34, 42 | three integer words, then 1 | established |
| 35, 43 | three floats, then 1.0 | established |
| 36, 44 | no values loaded, count code 3 (the values are the descriptor's words) | established |
| 37, 45 | no value (count zero) | established |
| 46 | element count from bits 28:24 of word 0 (15 gives the single value 1, 16 gives 0, other counts the descriptor's words) | established |
| 21, 25, 29, 47 to 58 | no loads; the descriptor's words are returned with count code 5 (four values) | established |

**inferred** that the colour forms convert signed and unsigned integer colour state to the floats that glGet returns, with the three scale words being per-channel-group colour scales kept in the hardware-state area (`opengl/opengl.md` make-current). Which GL query uses which descriptor is **established** from the callers. `__glOdysseyDoGet` (the Odyssey GL driver state query assembly unit, N32 0x0d986380-0x0d986bf3) calls `__glOdyGetFromShadow` (0x0d986300-0x0d98637f) with slot 0 for `GL_CURRENT_INDEX` (0x0b01), 1 for `GL_CURRENT_COLOR` (0x0b00), 2 for `GL_CURRENT_NORMAL` (0x0b02), 4 for `GL_CURRENT_TEXTURE_COORDS` (0x0b03) and 6 for `GL_EDGE_FLAG` (0x0b43). `__glOdysseyUpdateRasterPos` (0x0d986d00-0x0d986dcb) reads the board with selector 3 and decodes slot 2 or 3 (by the context byte at 3220) into context +384, then slot 4 into context +288. The slot table starts at the pointer held at context +0x16d24, the shared buffer whose word 124 is the read-back sequence number (`buzz/README.md` section 4); slot 6 therefore overlaps that word. `__glOdysseyInitKernel` (the Odyssey GL driver pixmap object assembly unit, N32 0x0d9c63c0-0x0d9c664f) takes the pointer from the reply of `MMattach` (ioctl `0x6f640000`, reply doubleword at offset 40) and stores the pointer minus 2304 at context +27944, so the table follows a 2304-byte area, the size of the saved record that the kernel's `odsyResetHwShadow` clears. No libGLcore code stores into the table: the pointer is loaded in four places (`__glOdyGetFromHardware`, `__glOdyGetFromShadow`, `__glOdysseyUpdateRasterPos` and one routine in the Odyssey GL driver evaluator assembly unit), and each only reads through it. Who fills it: the board. The kernel programs board register 0x4014 (the glGet write-back offset) with a cache-line offset of 18: 18 x 128 = 2304 bytes, which is where this table starts after the saved record (`buzz/README.md` section 10); that the board writes its glGet results there is **inferred**. **inferred** (register name, value and offset agree; the write is the board's and not visible in software). Its contents are the context's current state at the read-back, so there is no fixed value to record; the decode forms above say how libGLcore reads it.

## The raster position and the depth of a glDrawPixels image

Read from the N32 libGLcore (6.5.30m): the Odyssey GL driver raster position assembly unit, the Odyssey GL driver state query assembly unit, the Odyssey GL driver image utility assembly unit, the Odyssey GL driver image move assembly unit, the Odyssey GL driver transform assembly unit.

- **established.** The raster position is computed on the host. `__glOdysseyRasterPosGeneral` (N32 0x0d9ca3b0-0x0d9ca95b) copies the object position to context +256 to +268, transforms it through the context's 2, 3 or 4-component procedure (the table at context +29716, words +248, +252, +256), runs `__glClipCheckAll`, and sets the valid byte at context +452. It then sends the markers 15608 to 15611 (0x3cf8 to 0x3cfb), each with 16 zero words, sets the byte at context +0x10000-22724 to 1, and calls the validated vertex procedure (context +252) with the flags at context +28132 OR 0x1d, the procedure pointer at +12060 temporarily replaced by the one at +12068.
- **established.** In GL_RENDER the board is asked back only for what it lights or generates. If the enable word at context +1792 has none of the bits 0x3c0040 and the 4x4 matrix behind context +29736 is the identity, nothing is read back. Otherwise `__glOdysseyUpdateRasterPos` (N32 0x0d986d00-0x0d986dcb) reads the board with selector 3 and decodes the colour into context +384 and the texture coordinate into context +288 (the shadow slots in "The 20-byte shadow descriptors" above). The window position, depth included, never comes from the board. **inferred:** the 0x3cf8 to 0x3cfb blocks and the procedure swap route the vertex to the board's lighting and texture generation for the raster position.
- **established.** The depth reaches the board in the image's box record. The DMA image path `__glOdysseyImageMovePixelsDMAtoGfx` sends `0x00014400` (primitive begin) with operand 10, then `0xcf80a92f` with ten floats taken from context +0x10000-26940 to -26904, then `0x8080c800` with two zero words. Operands 4 and 5 are one destination corner (x, y), operands 7 and 8 the opposite corner, and operands 6 and 9 both carry the same depth value (the stores at N32 0x0d9bab50 on). Operands 0 to 3 are the source fields set up before the loop.
- **established.** The depth is computed only when bit 16 of the pixel-mode word at context +31740 is set (the test `sll 15; bltz` after `__glOdysseyImageCalcXferReadParams`); otherwise the box carries 0. **inferred:** bit 16 is the depth-test enable of that word, since the piglit test whose result depends on this (`gl-1.0-drawpixels-depth-test`) enables GL_DEPTH_TEST, and the X module's glyph records, which are not depth-tested, carry zeros in those operands (`buzz/README.md` section 11).
- **established.** `__glOdysseyImageCalcOdyEyeSpaceRasterPosZ` (N32 0x0d9c21b0-0x0d9c222f) forms the value from the object position P (context +256 to +268) and two rows of a combined matrix at context +0x10000-27224 (A) and +0x10000-27192 (B): (A . P) / (B . P), plus the double constant 0x3ea0c6f7a0b5ed8d (about 5.0e-7), rounded to single. The copy path (`__glOdysseyImageMovePixelsCopy`) and the texture-image path call the same routine; so does glBitmap (the Odyssey GL driver bitmap assembly unit).
- **established.** `__glOdysseyValidateMatrixComb` (the Odyssey GL driver transform assembly unit) writes both rows. B is built from columns of the matrix the procedure works on; A additionally folds in the doubles at context +0x10000+26056 and +26064 (their difference halved), the float at context +1736 scaled by 16 and negated, the float at +1740 scaled by 16, and the factor 0x3feffffffaa19c47 (just under 1). Which context fields these are is **unknown**.
- **traced** (driver in IRIS) **and measured** (V10): the value is normalised-device z on a scale of 4294950912 per unit, offset by one unit: for raster z 0, 0.5 and 1 under `glOrtho(0, w, 0, h, 2, -2)` (normalised z 0, 0.25 and 0.5) operand 6 is 4294951000, 5368688600 and 6442426400. It is the same under `glDepthRange(0.25, 0.75)`, so the depth range is not folded in. The V10 stores 0.5000010, 0.6249990 and 0.7499999 for the default range, and 0.5000010 and 0.6249990 for raster z 0 and 1 under (0.25, 0.75): the board maps the box value through the current depth range, as it does a vertex's depth. With depth testing off the box carries 0 and the image leaves the depth buffer alone (it reads back 1.0 after a clear to 1.0). The scale 4294950912 is the one the emulator's model uses for the depth row of the combined matrix (2^32 - 16384); its derivation on the board is **unknown**.
- **established.** `__glOdysseyImageSaveUserBuzzRasterState` and `__glOdysseyImageLoadBuzzRasterState` (the Odyssey GL driver image utility assembly unit) save the user's state words (context +31920 to +31964, +31740 to +31804, +31836, and context +0x10000 words around -26984, -29724, -29464, -29332) into a record at context +0x11bf0 and load either that record or an image record at +0x11cc4 in their place, then mark the state words dirty (OR 0x03239387 into context +0x16960) and request a validation. The image draws run under the loaded record and restore the user's afterwards.

## Strings and limits software sees from the library

Release 6.5.30m, `usr/gfx/arch/IP30ODSY32/libGLcore.so` and `libGL.so`. **Established** (strings read in full, with the stores that install them) unless marked.

- **Version and extensions.** The Odyssey context set-up stores the version string "1.2 Irix 6.5" (0x0dae8b00) and the extension string at 0x0dae8760 into the context (the Odyssey GL driver context assembly unit, stores to context +3580 and +3584). The 43 names are `GL_ARB_imaging`, `GL_EXT_abgr`, `_blend_color`, `_blend_logic_op`, `_blend_minmax`, `_blend_subtract`, `_convolution`, `_copy_texture`, `_histogram`, `_packed_pixels`, `_polygon_offset`, `_subtexture`, `GL_EXT_texture`, `_texture3D`, `_texture_env_add`, `_texture_object`, `_vertex_array`, `GL_INGR_interlace_read`, `GL_SGI_color_matrix`, `_color_table`, `_texture_color_table`, `GL_SGIS_detail_texture`, `_fog_function`, `_pixel_texture`, `_texture_border_clamp`, `_texture_color_mask`, `_texture_edge_clamp`, `_texture_lod`, `GL_SGIX_async`, `_async_pixel`, `_blend_alpha_minmax`, `_convolution_accuracy`, `_fog_offset`, `_fragment_lighting`, `_interlace`, `_list_priority`, `_resample`, `_scalebias_hint`, `_subsample`, `_texture_coordinate_clamp`, `_texture_lod_bias`, `_texture_scale_bias` and `_vertex_preclip`, in that order. `GL_SGIS_multisample` and `GL_SGIX_pbuffer` are not in it (the second is a GLX name). The generic software context of the same library carries "1.1 Irix 6.5" and a shorter list; the Odyssey set-up overwrites both.
- **Renderer string.** The set-up (`GetBoardInfo`, 0x0d965310) formats it as `VPRO/%c/%d%s` (string 0x0dae8198): the letter is A, B or N for variant 0, 1 or 2 (a question mark otherwise), the number is the board memory word from the kernel's information record (context +0x16a54, 32 or 128 on shipped boards, **inferred** to be megabytes from the 128 threshold below), and the suffix is the empty string or "/2" by the word at context +27240 (the 0x16a68 word; what it flags is **unknown**). **inferred** example: a 128 MB variant-1 board gives `VPRO/B/128`.
- **Renderer string per board revision.** The kernel side of the three inputs is read, so the text can be written out by board. The library asks for the information record with the same request the other families use (ioctl 102 in `__glOdysseyGetBoardInfoRaw`, 0xd9ec158 in the 6.5.30 `IP30ODSY` library, a 588-byte reply copied to context +0x16a20) and `GetBoardInfo` (0xd967c20 in that library, format call at 0xd967cdc) reads three words from the copy: reply +52 (context +0x16a54), +72 (+0x16a68) and +80 (+0x16a70). The kernel's information reply starts at board record +200 (`gf_OdsyInfo`, `odsy.o` 0x0), so the words are record +252, +272 and +280. **Established** (shipped code read in full): record +252 is the SDRAM size code of `odsyGatherInfo` (32, 64, 128 or 33 for code 3), and record +280 is 0 for revision nibbles 1 to 3 and 1 for 9 to 15 (the table in [devices/board/README.md](../../devices/board/README.md)), so the letter is A for the first and B for the second and never N or `?` on a kernel that ran `odsyGatherInfo`. Record +272 is not stored by any routine in the 6.5.30 `odyssey.a` objects read (the only stores at that offset are to a stack frame and to an unrelated shadow record), so the `/2` suffix is **inferred** never to be printed on shipped kernels. `GL_VERSION` is the constant `1.2 Irix 6.5`, stored with the renderer pointer at 0xd96e574 (renderer, record text buffer at context +0x7b50) and 0xd96e578 (version), with no board input. Resulting text, inferred for each case:

| Revision nibble at board +0x04 | SDRAM code at +0x106c bits 31:30 | `GL_RENDERER` |
|---|---|---|
| 1, 2 or 3 | 0, 1, 2, 3 | `VPRO/A/32`, `VPRO/A/64`, `VPRO/A/128`, `VPRO/A/33` |
| 9 to 15 | 0, 1, 2, 3 | `VPRO/B/32`, `VPRO/B/64`, `VPRO/B/128`, `VPRO/B/33` |
| 0, 4 to 8 | any | no valid text: the attach path reports "Invalid buzz rev type" |

The text always starts `VPRO/`. The shipped boards the repository documents read 32 or 128 here, so `VPRO/A/32` and `VPRO/B/128` are the expected common forms; which product (V6, V8, V10, V12) carries which pair is **unknown** from software.
- **10/10/10/2 visuals.** **Established** (table contents read in full from the 6.5.30 `usr/lib/X11/dyDDX/odyssey.so`; the 6.5 base media has no Odyssey module): the visual array `odsyVisuals` (0x6145f8, 53 records) has five 30-plane TrueColor window visuals (records 44 to 48, 0x614c28 to 0x614cb8; masks 0x3ff, 0xffc00, 0x3ff00000) whose capability records in `odsyCapabilityInfo` (0x614d70; records for visuals 44 to 52 from 0x616b20) give red, green and blue size 10 and alpha 2: two single-buffered (depth 24, stencil 0 or 8) and three double-buffered (depth none or 24, stencil 0 or 8), no stereo or multisample. Records 49 to 52 share the same 30-plane layout as 12/12/12/12. `odsyInit` (0x44f890; the flag word is read at 0x44fb9c) keeps a visual only if a selector word in `odsyPixelFmt` (0x6173e0) has the mask bit of the configured framebuffer depth. Bit 0 is the 8-byte configuration and bit 1 the 16-byte one: the loop accepts only index 2 and index 3 of the four-entry table {2, 4, 8, 16} (the table is bytes per pixel in the module's reading, [display README](../../devices/display/README.md#which-visuals-a-board-offers-x-module)). The selector words of visuals 44 to 48 are 3, 3, 1, 2 and 2 (read in the table; the same words are listed by the display page): the two single-buffered visuals (44, 45) are offered at both depths, the first double-buffered visual (46, no depth buffer) only at the 8-byte depth, and the two depth-buffered double-buffered visuals (47, 48) only at the 16-byte depth, so every depth keeps at least one 10-bit visual. The 12-bit visuals (49 to 52) also need 128 MB of board memory. The mapping of the depth index to `setmon -d` (8 or 16 bytes per pixel in the man page) is **inferred**: the index is read from the per-board timing-table file by `odsyDefaultTTExists`, and the write of that file by `setmon` was not traced; the order of the capability attributes is also **inferred**. They are X window visuals; the module has no separate pbuffer configuration table, so pbuffer use of them is **unknown**. No string in the module, `setmon` or `gfxinit` links a 10-bit name to a video format.
- **Largest texture dimension.** Context +0xe8c is 0x800 when the memory word is at least 128 and 0x200 otherwise, so a 32 MB board reports 512 and a 128 MB board 2048 (**established** as code; that `glGetIntegerv(GL_MAX_TEXTURE_SIZE)` returns this word is **inferred**).
- **The client library's own list.** `libGL.so` holds a longer extension string (it names, among others, `GL_SGIS_multisample`, `GL_SGIS_texture4D`, `GL_SGIX_clipmap`, `GL_SGIX_shadow` and `GL_SGIX_sprite`) that the Odyssey context does not set; which string a direct or an indirect context reports was not traced (**unknown**). `libGLcore.so` holds no string containing `clipmap`.
- **GLX.** `libGL.so` carries the GLX version string "1.3 Irix 6.5" and the extension names `GLX_ARB_get_proc_address`, `GLX_EXT_import_context`, `_visual_info`, `_visual_rating`, `GLX_SGI_make_current_read`, `_swap_control`, `_video_sync`, `GLX_SGIS_color_range`, `_multisample`, `GLX_SGIX_fbconfig`, `_fbconfig_float`, `_hyperpipe`, `_pbuffer`, `_swap_barrier`, `_swap_group`, `_video_resize` and `_video_source`.
- **Accumulation.** An accumulation depth of 16 is the host float buffer and 24 the board-resident one ([libglcore-odyssey-reads.md](libglcore-odyssey-reads.md), `__glOdysseyInitAccum`).
- **Frame-buffer depths the X module offers.** 8 and 16 only (table at 0x01738240 of `odyssey.so`), with accumulation type 0 or 1 ([board.md](../../devices/board/README.md), [published-sources.md](../../references/documents/published-sources.md) first two leads).

## Selection as the Discreet desktop pick uses it

The clip pick behind the desktop's Export Image, Name, Cut and Colour Correct in Discreet Flame 9.5.1
(`flame_IRIX_6.5_64`) and Inferno 6.2.5 (`inferno_IRIX_6.5_n32`) is OpenGL selection. Addresses are in those
two executables; `Reel::pick` is the name in their dynamic symbol tables.

**Established** (Flame `Reel::pick` 0x1102c840, read whole): the routine calls `glSelectBuffer` with 100 words,
`glRenderMode(GL_SELECT)` (0x1c02), `glInitNames` and `glPushName(-1)`; sets a pick volume one pixel square at
the pointer (`GraphicsPick` 0x110da840, through `gluPickMatrix`); enables the scissor test on the reel; redraws
the reel's clips; and calls `glRenderMode(GL_RENDER)`. The names are the clip's index on the reel, a frame name
and a zone, 100 for the frame image and 101 to 105 for the items drawn over it. A zero hit count makes the
routine store -1 and return false. Any other count makes it return the three names of the first record (buffer
words 3, 4 and 5); it reads no depth, and no pixel, stencil or overlay plane. **Inferred** for Inferno
(`Reel::pick` 0x10d06800): the same GL calls and record words; only those parts of the routine were read.

**Established** (Flame 0x11001248) and **inferred** (Inferno 0x10ccd76c, read at its calls): the reel's click
handler drops a miss without a message and treats the click as a drag of the reel (`Reel::pointerCB`). On a hit
in zone 100 it hands the clip to `DesktopHotSpot` (Flame 0x10ff7140, Inferno 0x10cc4100), which runs the
desktop mode in force; if that returns zero the click is dropped the same way. **Inferred:** this handler is
the one behind the applications' `Reel(n)` log line.

**No board operation decides the hit on VPro.** **Established** (`IP30ODSY32/libGLcore.so` 6.5.30, `__glOdyim_RenderMode` 0xd96f780 and
`__glOdysseyValidateDispatchTable` 0xd970d30): entering
`GL_SELECT`, `__glOdysseyValidateDispatchTable` fills the context's dispatch table from the block the library
keeps for every mode other than render, which [the Odyssey reads](libglcore-odyssey-reads.md) identify as the
all-software table (`__glSoftim_*`), and `__glOdyim_RenderMode` then puts `__glTRim_Begin`, `__glTRim_End` and
the `__glTRim_` vertex entries in front of it unless `GL_ODY_STANDARD_SELECTION` is set. **Inferred:** hits are
therefore computed by the host processor, with no framebuffer or feedback readback from the board; not every
routine on that path has been read.
