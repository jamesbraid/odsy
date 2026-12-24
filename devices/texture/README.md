# texture

The texture unit is a block of the [BUZZ](../buzz/README.md) ASIC (SGI's VPro white paper puts the rasterization, texture and shading engine on the same chip as the transform engine), not a separate chip. Texture state words of the Odyssey command stream: environment, mode, LOD, offset and target blocks, and the opcodes that carry them.

Source: odsy binary analysis of the shipped GL library texture routines.

The values are in [registers.toml](registers.toml), each graded and sourced, and the generated reference page is [registers.md](registers.md).

Notes on this unit: [texture-formats.md](texture-formats.md), [texture-state.md](texture-state.md).

Also searched as: texture mode word 4 (TEXMODE4), sampler word 4, sampler word 6, level word 1, level descriptor, texture offset code, stored-border (bordered) 3D texture, zoom-move sampler, pixel-to-texture move.

## Short answers

Grades: **established**, **inferred**, **unknown**. A fact read only from the shipped library, kernel or tools is **established** only for what that software does and expects, not for what the board does: "**established** (code read)" says the code does this, and "**established**" from a manual is that document's statement. Nothing on this page is established from a board. The library routines are in IRIX 6.5.30m N32 `libGLcore.so` (`usr/gfx/arch/IP30ODSY32/`). Details and addresses are in [texture-formats.md](texture-formats.md).

- **Sampler word 4, bits 22:18 and bit 0 (the context-kept field).** Bit 0 is the texture colour-table enable, set by `glEnable(GL_TEXTURE_COLOR_TABLE_SGI)` and by the pixel-transfer table step. **established** as the library's write; that it means "look up through the table" is **inferred**. Bits 22:20 are the format code of the table last stored: 0 none, 1 alpha, 2 luminance, 3 luminance-alpha, 4 intensity, 5 RGB, 6 RGBA. **established**. Bit 18 is an image-step flag: set only while a pixel-transfer step draws, from the library's default image state (word 4 = 0x03640000). **established**. Bit 19 is never written. What the board does with bits 22:18 or with bit 18 is **unknown**: no shipped software reads them back. The pixel-to-texture move for `glPixelZoom` writes none of them, so its word 4 is that default (class value 6 in bits 25:23, table code 6 in bits 22:20, bit 18) with bit 0 clear. **established** for the words, **inferred** that a clear bit 0 makes the table code inert and the move a plain 2D image draw.
- **Stored-border levels and 3D slices at any size.** Yes. The 16-texel origin shift and the 15 leading slices are `(16 - border) & 15` on each axis and do not depend on the texture size. The row pitch is `ceil((W - 2b) / 16)` rounded up to even, plus 2b tiles. Slice z starts at `(z + ((16 - b) & 15))` slice strides, where the stride is the slice tile count rounded up to a power of two times `(2 << c) x 16` address units for size code c. **established** as library arithmetic, checked at 4x4x4, 2x2x2 and 128x128x64. That the board reads the data where the library put it is **inferred**; no register carries the 15-slice offset.
- **Offset code 2 in level word 1 bits 28:26.** The library can store it: only the pixel-to-texture move writes a non-zero code, and it writes 2 for source pair (2,2) and 0 for the six other legal pairs. **established**. No traced caller supplies pair (2,2), so code 2 is **inferred** unreachable in shipped software. The board's reaction to codes 1 to 7 is **unknown**. **Test that settles it:** on a real board, bind one 2D texture with a recognisable pattern, send its level word 1 with each code 0 to 7 in turn, draw one textured rectangle for each and read the frame back; a code the board ignores draws the same image as code 0, and a code that shifts the sample position moves the image by a whole texel or more.
- **Sampler word 6 bit 24 against word 4 bit 28.** They are complements wherever the texture code writes them (validation and the hardware downsample). **established**. They can disagree in the convolution steps of a pixel transfer, which set word 4 bit 28 whatever the bound texture's border is. **established** for two steps, **inferred** for the rest. The pixel-to-texture move writes neither. Board behaviour with both set or both clear: **unknown**. **Test that settles it:** draw one bordered texture four times with the two bits set to each of the four combinations and compare the read-back images; if the board takes the offset from one bit, the images that share that bit's value agree and the other bit has no effect.

## Texture memory on each board kind, and paging

Grades as above. "Established" for the kernel and library means what the shipped code does; what the board does with the fields it receives is not established by that code.

- **One pool, no separate texture memory.** All four marketed boards (V6, V8, V10, V12) keep commands, frame buffers and textures in the one board SDRAM pool. **Inferred**: no capture or source shows a second memory, and the kernel's board-memory manager books textures against the board's memory budget ([texture-formats.md](texture-formats.md), "How large one texture can be").
- **Size ceilings by board.** Two vendor datasheets give up to 8 MB of texture memory on a V6 or V10 (32 MB boards) and up to 104 MB on a V8 or V12 (128 MB boards): the Octane2 datasheet (p. 4, graphics-memory list: V6 and V10 "up to 8MB", V8 and V12 "up to 104MB") and the Fuel datasheet (3215, p. 2: V10 32 MB "up to 8MB", V12 128 MB "up to 104MB"). **Established** as those documents' statements; the datasheets are the stronger source and the only one for 8 MB. The porting guide (007-4271-001) lists "up to 104 MB of texture memory" among the product's features (p. 2, no board named) and gives V6 as 32 MB and V8 as 128 MB (p. 3), but states no 8 MB figure; a Usenet post (`<pcPWb.1824$hm4.901@newsread3.news.atl.earthlink.net>`, a user's report) gives the same 8 MB and 104 MB. The figures are vendor maxima ("up to"); that a texture can reach them on the board is **inferred**. With the dual channel option a V12 drops to 80 MB (Octane2 datasheet p. 4, Fuel datasheet p. 2; reason in the [board page](../board/README.md#published-board-facts-guides-datasheets-and-the-revision-003-diagnostic-reference)). The driver's largest-texture word is 512 on a board under 128 MB and 2048 otherwise, **established** as code ([opengl.md](../../software/opengl/opengl.md)); that `GL_MAX_TEXTURE_SIZE` returns that word is **inferred**. An environment variable (`GL_ODY_*`) can override the fast-path defaults, but this limit has no override read.
- **Paging on a full small board.** When the pool fills, the kernel's memory manager copies objects to a backing store in host memory and back, through the DMA engine, as raw copies. Its header builder sets two words from the object's bytes a texel, **established** from the kernel's backing-store transfer routine (`odsy_pmm.o`):

  | Bytes a texel | Header word 4 | Header word 7, in | Header word 7, out |
  | --- | --- | --- | --- |
  | 2 | `0x1001` | `0x32000000` | `0x33000000` |
  | 4 | `0x13002` | `0x32010000` | `0x33010000` |
  | 8 | `0x25004` | `0x32020000` | `0x33020000` |

  A 16-byte object logs a severity-4 message and takes the 8-byte code; a 32-byte object, and any other size, take the code from a stack word nothing wrote, so no header is predictable for them. The library's texture allocator books at most 8 bytes a texel, so stock software never pages the other sizes (**established**). The transfer routine and its header are in [kernel driver functions](../../software/kernel/driver-functions.md) and [pixel paths](../buzz/pixel-paths.md).
- **Texel layout in board memory: unknown.** No shipped code reads the bytes of a backing-store page, so software cannot see the layout as long as a page-out followed by a page-in returns every texel unchanged (**inferred**). A capture of a real V6's paged bytes for a known texture would settle the component order, bit widths and byte order.

## What the published manuals say about texturing

Printed page numbers. **Established** as statements of the documents, which are hardware-facing; the library and kernel pages above remain software expectations for what the board does with a word.

- **Features (007-4271-001, Table 2-2, p. 18).** Texture types 1D, 2D and 3D, including borders; point, bilinear and trilinear filtering; 12-bit RGBA post-interpolation lookup tables; maximum dimension 32K, up to board memory size. All textures, 3D included, are perspective-correct. The default border colour is (0,0,0,0) and edge texels interpolate with the border unless the wrap mode is repeat. Mipmapping is not supported with 3D textures: a mipmap filter request falls back to nearest or linear. 24-bit textures are not supported. The supported internal formats are listed on p. 17.
- **Memory (p. 17, p. 2).** Texture memory is shared with the on-board framebuffer SDRAM, and its size is not constant, so the guide says to find the maximum with the texture proxy mechanism. Oversubscribing texture memory makes textures swap to the host; the product has up to 104 MB of texture memory. The same 104 MB is in the Octane2 and Fuel datasheets, which also give the 8 MB figure for 32 MB boards ([size ceilings](#texture-memory-on-each-board-kind-and-paging) above); the guide's "up to" is the maximum, consistent with the proxy advice (**inferred**).
- **Ordering of loads (p. 23).** The board supports non-blocking texture loads and pixel reads and draws, so other graphics operations can proceed after a load request; the program must synchronise to guarantee the data is resident before drawing with it begins. How an individual state word orders against drawing already queued is not stated: **unknown**, and a diagnostic frame that changes one word between two draws on a real board would settle it.
- **Diagnostics (108-0314-003, pp. 12-14 and 20).** The diagnostic's DMA parameter files name the storage sizes the formatters accept in board memory (1, 2, 4, 6, 8, 16 and 32 bytes a pixel) and a `-texture` test group that runs one 3D checker test. They give sizes, not a texel byte or component order. The `-reset` option (p. 22) "resets all the hardware on the graphics board" and must be run before the raster, texture and shader tests; no register values are given.
- **Searched, nothing found.** The diagnostic reference 108-0314-001 and -003 and the porting guide 007-4271-001 hold no texture-unit register reset values, byte order of a stored texel or erratum.

## Used by

- [Odyssey driver routines of `libGLcore.so`, read one by one](../../software/opengl/libglcore-odyssey-reads.md)
- [OpenGL core and X module notes](../../software/opengl/opengl.md)

## Behaviour checklist

| Item | Answer |
| --- | --- |
| register map | [registers.md](registers.md). Sampler word 4 (TEXMODE4) is not in registers.toml (the other words are its MODE_W entries); it is in [sampler word 4](texture-formats.md#sampler-word-4-the-context-kept-field-bits-2218-and-bit-0) and [BUZZ.h](../buzz/BUZZ.h) |
| reset values | Unknown: the board's reset content of the level table, sampler words and colour table; the diagnostic reference's reset command (108-0314-003 p. 22) gives no values and the library sends the words before any textured draw; would be settled by a board capture that draws once after reset with nothing sent, a step that needs a proposal first |
| bring-up sequence | [first switch-in after board start replays everything](../board/interrupts-fifo-reset.md#reset-values-of-drawing-state); the library fills the level table in [level table: which entries and which bits the library writes](texture-state.md#level-table-which-entries-and-which-bits-the-library-writes) |
| interrupts | Not applicable: inferred, not established; texture state words are ordinary command-FIFO words and none of the named bits of the board's flags register (BUZZ.h) concerns texturing, and 108-0314-001, 108-0314-003 and 007-4271-001 name no texture interrupt (full text searched); draw completion, paging and FIFO interrupts belong to the board ([interrupts](../board/interrupts-fifo-reset.md#interrupts)) |
| DMA and descriptor formats | [what reaches the engine](../dma/README.md#what-reaches-the-engine) (texture levels and colour tables travel as memory-object transfers); paging headers in [texture memory on each board kind, and paging](#texture-memory-on-each-board-kind-and-paging) |
| byte order | Unknown: the byte and component order of a texel stored in board memory (the command words follow the [byte lanes](../board/fifo-ports-and-credits.md#byte-lanes-what-a-little-endian-cpu-changes)); would be settled by a capture of a real V6's paged-out bytes for a known texture (the held manuals give only storage sizes, see [what the published manuals say](#what-the-published-manuals-say-about-texturing)) |
| error behaviour | [wider limits the library applies](texture-state.md#wider-limits-the-library-applies) (library errors). Unknown: the board's behaviour on a level entry past 63, on a mixed wrap, and on offset codes 1 to 7 ([offset code](texture-formats.md#the-offset-code-level-word-1-bits-2826-and-the-offset-flag-pair)); would be settled by a published description of the unit's error handling, which the held manuals do not give |
| timing and ordering | [what the published manuals say about texturing](#what-the-published-manuals-say-about-texturing) (non-blocking loads need synchronising). Unknown: whether a texture state word takes effect against drawing already queued; would be settled by a published description of command ordering, which the held manuals do not give |
| revision differences | Unknown: whether the texture unit differs between BUZZ revision A (V6, V8) and revision B (V10, V12) ([BUZZ](../buzz/README.md)); no texture-specific revision note is held; would be settled by a published revision note for the texture unit. Board memory differs by board kind: [texture memory on each board kind, and paging](#texture-memory-on-each-board-kind-and-paging) |
| software expectations | [texture state the library sends](texture-state.md#routines-read-for-this-chapter) and [the format table](texture-formats.md#who-writes-the-field) |
| pixel formats and arithmetic | [the format table](texture-formats.md#the-table) |
| algorithms | [mipmap level of detail: the diagonal rule](texture-state.md#mipmap-level-of-detail-the-diagonal-rule) |
| errata and driver workarounds | Unknown: any board erratum or driver workaround for texturing; none is named in 108-0314-001, 108-0314-003, 007-4271-001 or the shipped code read; would be settled by a service bulletin or a later issue of the diagnostic reference |
| board wiring | Not applicable: the texture unit is a block inside BUZZ, not a chip ([BUZZ](../buzz/README.md)), so any pin or interrupt line belongs to BUZZ; its board-level resource is the SDRAM pool ([board memory layout](../board/memory-layout.md)) |

Checklist: complete

## Cold read

Last read at 8d172eb6eb07 on 2026-12-24: 10 gaps fixed, 15 hardware-only, 9 model approximations listed below. Partial: whether the allocator's origin shift can differ per axis (the border arguments of `TexImage` were not traced); the paging header words 0x1001, 0x13002 and 0x25004 and the word 7 values (not re-read from `odsy_pmm.o`; no other page holds them).

- Filter weights, sub-texel position and LOD: the model filters by OpenGL's rules with widths of its own; the board's widths are unknown (Odyssey manual, texture filtering row).
- Mixed wrap: the model applies each axis's own wrap field; the board's result for a mixed state is unknown.
- Offset codes 1 to 7: the model treats them as code 0; the library sends 0 or 2.
- Sampler word 4 bits 14 and 22:18: the model ignores bit 14; with bit 0 set it looks up the colour table, and applies the alpha table only when bits 22:18 read 24.
- LOD word: the model reads 14-bit two's complement with eight fraction bits, matching the library's conversion; that the board reads it so is inferred.
- Colour table under 256 entries: the model uses the 256 replicated entries the library sends; board interpolation is unknown.
- Texel packing for 8, 12 and 24-bit formats and for ICC: the page gives none, so any model picks one.
- Level-table bits 29 and 19:12: the model ignores them, and an entry index past 63 wraps to the start of the table.
- 3D mipmap filter: the model filters further levels placed after entry 0's, which the library never describes; the porting guide says the request falls back to nearest or linear.
