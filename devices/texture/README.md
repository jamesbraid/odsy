# texture

Texture state words of the Odyssey command stream: environment, mode, LOD, offset and target blocks, and the opcodes that carry them.

Source: odsy binary analysis of the shipped GL library texture routines.

The values are in [registers.toml](registers.toml), each graded and sourced, and the generated reference page is [registers.md](registers.md).

Notes on this unit: [texture-formats.md](texture-formats.md), [texture-state.md](texture-state.md).

Also searched as: texture mode word 4 (TEXMODE4), sampler word 4, sampler word 6, level word 1, level descriptor, texture offset code, stored-border (bordered) 3D texture, zoom-move sampler, pixel-to-texture move.

## Short answers

Grades: **established** (code read), **inferred**, **unknown**. IRIX 6.5.30m N32 `libGLcore.so` (`usr/gfx/arch/IP30ODSY32/`). Details and addresses are in [texture-formats.md](texture-formats.md).

- **Sampler word 4, bits 22:18 and bit 0 (the context-kept field).** Bit 0 is the texture colour-table enable, set by `glEnable(GL_TEXTURE_COLOR_TABLE_SGI)` and by the pixel-transfer table step. **established** as the library's write; that it means "look up through the table" is **inferred**. Bits 22:20 are the format code of the table last stored: 0 none, 1 alpha, 2 luminance, 3 luminance-alpha, 4 intensity, 5 RGB, 6 RGBA. **established**. Bit 18 is an image-step flag: set only while a pixel-transfer step draws, from the library's default image state (word 4 = 0x03640000). **established**. Bit 19 is never written. What the board does with bits 22:18 or with bit 18 is **unknown**: no shipped software reads them back. The pixel-to-texture move for `glPixelZoom` writes none of them, so its word 4 is that default (class value 6 in bits 25:23, table code 6 in bits 22:20, bit 18) with bit 0 clear. **established** for the words, **inferred** that a clear bit 0 makes the table code inert and the move a plain 2D image draw.
- **Stored-border levels and 3D slices at any size.** Yes. The 16-texel origin shift and the 15 leading slices are `(16 - border) & 15` on each axis and do not depend on the texture size. The row pitch is `ceil((W - 2b) / 16)` rounded up to even, plus 2b tiles. Slice z starts at `(z + ((16 - b) & 15))` slice strides, where the stride is the slice tile count rounded up to a power of two times `(2 << c) x 16` address units for size code c. **established** as library arithmetic, checked at 4x4x4, 2x2x2 and 128x128x64. That the board reads the data where the library put it is **inferred**; no register carries the 15-slice offset.
- **Offset code 2 in level word 1 bits 28:26.** The library can store it: only the pixel-to-texture move writes a non-zero code, and it writes 2 for source pair (2,2) and 0 for the six other legal pairs. **established**. No traced caller supplies pair (2,2), so code 2 is **inferred** unreachable in shipped software. The board's reaction to codes 1 to 7 is **unknown**.
- **Sampler word 6 bit 24 against word 4 bit 28.** They are complements wherever the texture code writes them (validation and the hardware downsample). **established**. They can disagree in the convolution steps of a pixel transfer, which set word 4 bit 28 whatever the bound texture's border is. **established** for two steps, **inferred** for the rest. The pixel-to-texture move writes neither. Board behaviour with both set or both clear: **unknown**.

## Used by

- [Odyssey driver routines of `libGLcore.so`, read one by one](../../software/opengl/libglcore-odyssey-reads.md)
- [OpenGL core and X module notes](../../software/opengl/opengl.md)
