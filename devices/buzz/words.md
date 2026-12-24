# Command words, one entry each

Also searched as: VPro, Odyssey, `odsy`, BUZZ, V6 to V12, command FIFO words, raster mode word `0x0404`, culling, `0x203b`, `0x2031`.

Release IRIX 6.5.30m. A command word is a 32-bit value the host stores into the command FIFO (`board/board-registers.md`, 0x110000); the layouts are in `BUZZ.h` section 1. Every entry below starts with the full word, then says what it is, who stores it and how that was read. Senders are the routines whose `lui`/`ori` pair builds the constant in the N32 libGLcore (`usr/gfx/arch/IP30ODSY32/libGLcore.so`) or in the IP30 kernel objects. The labels are **established** (the constant and its sender read from the code) or **inferred** (a reading, with its reason). The older grouped tables are in [`tokens.md`](tokens.md).

## Vertex-position words stored to the FIFO

- `0x8080c800` (position slot, two operands, opcode 0x00, `libGLcore.so`): **established.**
  Built in 26 routines: `__glOdyim_Vertex2i` and `Vertex2s` with their vector, magnified, small-width and
  line forms, the display-list copies `__glOdylc_Vertex2i` and its bounding-box variants, and two image paths
  (`__glOdysseyImageMovePixelsDMAtoGfx`, `__glOdysseyProgramGenericConvolutionFilter`) that send a corner point.
  The kernel's `odsy_pnt2i` and `odsyDMAOps` store it too. **inferred** from the shared sender set that
  integer and short coordinates travel in one form, the board converting them.
- `0x8080c801` (position slot, two operands, opcode 0x01, `libGLcore.so`): **established.**
  The float twin of the previous word: 24 routines, `__glOdyim_Vertex2f` and `Vertex2d` with their vector,
  `_mag`, `_smallw` and `_line0` forms, and the `__glOdylc_Vertex2f` display-list copies. No kernel object
  builds it. Double-precision callers narrow to float before the store.
- `0x8080cc02` (position slot, three operands, opcode 0x02, `libGLcore.so`): **established.**
  Integer Vertex3 for `Vertex3i` and `Vertex3s` in 24 routines (immediate, display-list and bounding-box
  forms). Opposite to its float neighbour the scan finds no array path using it, so strided integer vertex
  arrays do not reach the board by this word.
- `0x8080cc03` (position slot, three operands, opcode 0x03, `libGLcore.so`): **established.**
  The busiest position word, built in 42 routines: the immediate and display-list Vertex3f and Vertex3d
  forms, and the vertex-array paths `__glOdysseyArraysInt_V3F`, `ArraysSep_C3F_V3F`, `ElementsInt_T2F_V3F`
  and their relatives, which step through client memory and send one word per vertex.
- `0x8080d004` (position slot, four operands, opcode 0x04, `libGLcore.so`): **established.**
  Integer Vertex4, sent by `__glOdyim_Vertex4i` and `Vertex4s` in 24 routines with the same
  `_mag`, `_smallw` and `_line0` specialisations as the other position words; the homogeneous w operand
  follows x, y and z.
- `0x8080d005` (position slot, four operands, opcode 0x05, `libGLcore.so`): **established.**
  Float Vertex4 in 26 routines. Besides `__glOdyim_Vertex4f` and `Vertex4d` it comes from the clipped-vertex
  senders `__glOdysseyClipCheck` and `__glOdysseySoftClipRenderTriangleFast`, which store clip-space
  vertices after software clipping; **inferred** that the board treats those as already homogeneous.

## Normal and texture-coordinate words stored to the FIFO

- `0xc18093ff` (normal slot, four operands, opcode 0x3ff, `libGLcore.so`): **established.**
  `__glOdysseyInitLighting` stores it once, ahead of the material words, with operands 0, 0, 1, 1; the scan
  finds no other sender. Bit 14 is clear, unlike every other attribute word, and the opcode is outside the
  data-type numbering; the choice made by opcode 0x3ff on the board is unknown.
- `0xc180cc16` (normal slot, three operands, opcode 0x16, `libGLcore.so`): **established.**
  Signed-byte normal, sent by `__glOdyim_Normal3b`, `Normal3bv` and the display-list `__glOdylc_Normal3b`
  forms, four routines in all. **inferred** that the board scales the raw byte operands to unit range, since the senders do no conversion.
  The library's own read-back of the board's saved current normal gives the rule it assumes (**established** as library
  code, 6.5.30m N32 `libGLcore.so`: the shadow decoder at 0xd985b90 takes the low six bits of a descriptor's first word,
  which equal the opcode of the word the board last saw, as the form number, and sends form 22 to 0xd9861a8). Each of the
  three operands x becomes (2x + 1) times a scale held in the context at +3552, as the same decoder does for byte colours.
  The scale is the unit word at +3544 divided by 255.0 (the context reset at 0xda33eb0 stores it just before 0xda34020; the
  early context initialiser at 0xda33990 sets the unit word to 1.0, so the scale is 1/255). **inferred** that the board uses the same rule: a read-back that
  disagreed with what the board lit with would break glGet of the current normal. Whether the board clamps is unknown.
- `0xc180cc17` (normal slot, three operands, opcode 0x17, `libGLcore.so`): **established.**
  Signed-short normal from six routines: the immediate and display-list `Normal3s` forms and the strided
  array routine `__glOdysseyArraysSep_N3S_V3F`, the only array path in libGLcore that carries short normals.
  Read-back form 23 (0xd986140) is the same rule with the scale at +3560, 1/65535 for a unit word of 1.0 (divisor 65535.0).
- `0xc180cc18` (normal slot, three operands, opcode 0x18, `libGLcore.so`): **established.**
  Signed-int normal sent by `__glOdyim_Normal3i`, `Normal3iv` and their display-list twins, four routines. It
  is the middle of the three integer forms, between short and the float word that follows.
  Read-back form 24 (0xd9860e0) forms 1.0 + 2.0 x float(x) in single precision, then multiplies by the scale at +3568,
  which is 1.0 divided by 4294964992.0 (the single 0x4f7ffff7, not 2^32 - 1) for a unit word of 1.0. **established** as
  library code. The extremes -2^31 and 2^31 - 1 therefore read back as about -1.0000005 and +1.0000005: the host rule is
  not exact at the ends, and the board's own scale is **unknown**.
- `0xc180cc19` (normal slot, three operands, opcode 0x19, `libGLcore.so`): **established.**
  Float normal built in 17 routines, the widest sender set in the normal slot: `Normal3f`, `Normal3d` and
  their vector forms, and the array routines that hold normals as floats. It is also the form
  `__glOdysseyInitLighting` implies for the default normal 0, 0, 1.
- `0xc280cc1c` (slot 2, three operands, opcode 0x1c): **established.**
  Stored by `odsyResetHwShadow` (`odsy_ctxsw.o`) as slot 2's default word when it rebuilds the vertex shadow;
  no routine in libGLcore builds it. The slot sits between the normal and texture slots and takes three
  operands. What attribute slot 2 carries is unknown (a secondary colour is consistent with the count).
- `0xc380c41e` (texture slot, one operand, opcode 0x1e, `libGLcore.so`): **established.**
  Integer TexCoord1 for `TexCoord1i` and `TexCoord1s` in eight routines: the immediate, vector and
  display-list forms. The first of the eight texture opcodes, which run 1-component to 4-component, integer
  before float. The short forms `TexCoord1s` to `4s` sign-extend into the same words as the integer forms (read from the IP30 N32 library's disassembly).
- `0xc380c41f` (texture slot, one operand, opcode 0x1f, `libGLcore.so`): **established.**
  Float TexCoord1 from `__glOdyim_TexCoord1f`, `TexCoord1d` and their vector and display-list forms, eight
  routines. The float word of a pair always has bit 0 of the opcode set.
- `0xc380c820` (texture slot, two operands, opcode 0x20, `libGLcore.so`): **established.**
  Integer TexCoord2 (`TexCoord2i`, `TexCoord2s`) in eight routines, the s and t pair that a plain 2-D
  texture needs.
- `0xc380c821` (texture slot, two operands, opcode 0x21, `libGLcore.so`): **established.**
  Float TexCoord2, the most used texture word with twelve senders: `TexCoord2f`, `TexCoord2d`, their vector
  forms, and display-list copies.
- `0xc380cc22` (texture slot, three operands, opcode 0x22, `libGLcore.so`): **established.**
  Integer TexCoord3 from eight routines (`TexCoord3i`, `TexCoord3s` and vector and display-list forms).
  Three components select a 3-D texture or carry a projective coordinate.
- `0xc380cc23` (texture slot, three operands, opcode 0x23, `libGLcore.so`): **established.**
  Float TexCoord3 in eight routines, `TexCoord3f` and `TexCoord3d` with their vector and display-list
  forms.
- `0xc380d024` (texture slot, four operands, opcode 0x24, `libGLcore.so`): **established.**
  Integer TexCoord4 with the q operand last, from `TexCoord4i` and `TexCoord4s` in eight routines.
- `0xc380d025` (texture slot, four operands, opcode 0x25, `libGLcore.so`): **established.**
  Float TexCoord4 in ten routines, two more than the other texture words, because the clipped-vertex
  senders (`__glOdysseyClipCheck`) also use it for the projected texture coordinate they pass along.
- `0xc480c426` (slot 4, one operand, opcode 0x26): **established.**
  Stored by `odsyResetHwShadow` (`odsy_ctxsw.o`) as slot 4's default word, at four sites; no libGLcore routine
  builds it. Slot 4 sits between the texture and colour slots with a single operand; what it carries
  is unknown (a fog coordinate would fit the count).

## Colour and index words stored to the FIFO

- `0xc580c406` (colour slot, one operand, opcode 0x06, `libGLcore.so`): **established.**
  Integer colour index: `Indexi`, `Indexs` and `Indexub` with vector and display-list forms, 12 routines.
  The kernel textport's `odsy_color` and the text-port state set-up routine also store it to set its drawing colour index.
- `0xc580c407` (colour slot, one operand, opcode 0x07, `libGLcore.so`): **established.**
  Float colour index in nine routines (`Indexf`, `Indexd`, display-list forms) and in `__glOdysseyClipCheck`,
  which forwards the index of a clipped vertex.
- `0xc580cc08` (colour slot, three operands, opcode 0x08, `libGLcore.so`): **established.**
  Three unsigned bytes of RGB from `Color3ub`, `Color3ubv` and the display-list forms (four routines). It is
  also the one RGB colour word the kernel textport stores, in the text-port state set-up routine, where the 8-bit values are
  widened to 12 bits by repeating the nibble (`BUZZ.h`).
- `0xc580cc09` (colour slot, three operands, opcode 0x09, `libGLcore.so`): **established.**
  Unsigned-short RGB from `Color3us`, `Color3usv` and their display-list copies, the 16-bit form of
  the colour command.
- `0xc580cc0a` (colour slot, three operands, opcode 0x0a, `libGLcore.so`): **established.**
  Unsigned-int RGB, sent by `Color3ui` and `Color3uiv` in the immediate and display-list builds. 32-bit
  channels are passed unscaled; the scaling to the board's range is the board's work (inferred from the
  absence of any conversion in the senders).
- `0xc580cc0b` (colour slot, three operands, opcode 0x0b, `libGLcore.so`): **established.**
  Signed-byte RGB from `Color3b` and `Color3bv` (four routines); the signed forms follow the unsigned forms
  in the opcode order.
- `0xc580cc0c` (colour slot, three operands, opcode 0x0c, `libGLcore.so`): **established.**
  Signed-short RGB: `Color3s`, `Color3sv` and the display-list pair.
- `0xc580cc0d` (colour slot, three operands, opcode 0x0d, `libGLcore.so`): **established.**
  Signed-int RGB from `Color3i` and `Color3iv`, the last integer form before the float word.
- `0xc580cc0e` (colour slot, three operands, opcode 0x0e, `libGLcore.so`): **established.**
  Float RGB, the Color3 word with the most senders (12): `Color3f`, `Color3d`, vector and display-list forms.
- `0xc580d00f` (colour slot, four operands, opcode 0x0f, `libGLcore.so`): **established.**
  Unsigned-byte RGBA from `Color4ub`, `Color4ubv` and their display-list copies, the first of the seven
  Color4 forms.
- `0xc580d010` (colour slot, four operands, opcode 0x10, `libGLcore.so`): **established.**
  Unsigned-short RGBA from `Color4us`, `Color4usv` and display-list copies.
- `0xc580d011` (colour slot, four operands, opcode 0x11, `libGLcore.so`): **established.**
  Unsigned-int RGBA, sent by `Color4ui` and `Color4uiv` immediate and display-list forms.
- `0xc580d012` (colour slot, four operands, opcode 0x12, `libGLcore.so`): **established.**
  Signed-byte RGBA from `Color4b`, `Color4bv` and the display-list pair.
- `0xc580d013` (colour slot, four operands, opcode 0x13, `libGLcore.so`): **established.**
  Signed-short RGBA: `Color4s`, `Color4sv` and display-list copies.
- `0xc580d014` (colour slot, four operands, opcode 0x14, `libGLcore.so`): **established.**
  Signed-int RGBA from `Color4i` and `Color4iv`, immediate and display-list builds.
- `0xc580d015` (colour slot, four operands, opcode 0x15, `libGLcore.so`): **established.**
  Float RGBA with ten senders: `Color4f`, `Color4d` and their vector and display-list forms; the opcode that
  `__glOdysseyInitLighting` implies for default colours.

## Scratch-colour words stored to the FIFO

Slot 14 (top byte 0xce) is a second colour register: the `__glOdyim_Scratch*` entry points send the same
data types as slot 5 to it. What the board does with a scratch colour is unknown, so these entries state
who stores each word, not its effect.

- `0xce80c406` (scratch slot, one operand, opcode 0x06, `libGLcore.so`): **established.**
  Integer index for the scratch colour, sent by `__glOdyim_ScratchIndexi`, `ScratchIndexs` and `ScratchIndexub`
  with their vector forms, six routines.
- `0xce80c407` (scratch slot, one operand, opcode 0x07, `libGLcore.so`): **established.**
  Float index for the scratch colour from `ScratchIndexf` and `ScratchIndexd` with vector forms, four routines.
- `0xce80cc08` (scratch slot, three operands, opcode 0x08, `libGLcore.so`): **established.**
  Unsigned-byte scratch RGB, `ScratchColor3ub` and its vector form, two routines; the kernel's text-port state set-up routine
  also stores this word.
- `0xce80cc09` (scratch slot, three operands, opcode 0x09, `libGLcore.so`): **established.**
  Unsigned-short scratch RGB from the two `ScratchColor3us` routines.
- `0xce80cc0a` (scratch slot, three operands, opcode 0x0a, `libGLcore.so`): **established.**
  Unsigned-int scratch RGB, `ScratchColor3ui` and `ScratchColor3uiv`.
- `0xce80cc0b` (scratch slot, three operands, opcode 0x0b, `libGLcore.so`): **established.**
  Signed-byte scratch RGB sent by the two `ScratchColor3b` entry points.
- `0xce80cc0c` (scratch slot, three operands, opcode 0x0c, `libGLcore.so`): **established.**
  Signed-short scratch RGB, from `ScratchColor3s` and `ScratchColor3sv`.
- `0xce80cc0d` (scratch slot, three operands, opcode 0x0d, `libGLcore.so`): **established.**
  Signed-int scratch RGB, two routines named `ScratchColor3i` and `ScratchColor3iv`.
- `0xce80cc0e` (scratch slot, three operands, opcode 0x0e, `libGLcore.so`): **established.**
  Float scratch RGB with four senders: `ScratchColor3f`, `ScratchColor3d` and the vector forms.
- `0xce80d00f` (scratch slot, four operands, opcode 0x0f, `libGLcore.so`): **established.**
  Unsigned-byte scratch RGBA, two routines (`ScratchColor4ub`, `ScratchColor4ubv`).
- `0xce80d010` (scratch slot, four operands, opcode 0x10, `libGLcore.so`): **established.**
  Unsigned-short scratch RGBA from the `ScratchColor4us` pair.
- `0xce80d011` (scratch slot, four operands, opcode 0x11, `libGLcore.so`): **established.**
  Unsigned-int scratch RGBA from the `ScratchColor4ui` pair.
- `0xce80d012` (scratch slot, four operands, opcode 0x12, `libGLcore.so`): **established.**
  Signed-byte scratch RGBA from the `ScratchColor4b` pair.
- `0xce80d013` (scratch slot, four operands, opcode 0x13, `libGLcore.so`): **established.**
  Signed-short scratch RGBA from the `ScratchColor4s` pair.
- `0xce80d014` (scratch slot, four operands, opcode 0x14, `libGLcore.so`): **established.**
  Signed-int scratch RGBA from the `ScratchColor4i` pair.
- `0xce80d015` (scratch slot, four operands, opcode 0x15, `libGLcore.so`): **established.**
  Float scratch RGBA, four senders: `ScratchColor4f`, `ScratchColor4d` and their vector forms.

## Material words stored to the FIFO

`__glOdysseyInitLighting` (the Odyssey GL driver lighting assembly unit) sends one four-float word for each of slots 6 to 13 with the
OpenGL default material values. Both the clip senders and `__glOdysseyInitLighting` build these constants.

- `0xc680d02f` (slot 6, four operands, opcode 0x2f, `libGLcore.so`): **established.**
  Operands 0.2, 0.2, 0.2, 1.0, the default ambient colour, sent by `__glOdysseyInitLighting`,
  `__glOdysseyClipCheck` and `__glOdysseySoftClipRenderTriangleFast`. **inferred** as the front-face ambient
  material because the values are the OpenGL defaults and the slot opens the group.
- `0xc780d030` (slot 7, four operands, opcode 0x30, `libGLcore.so`): **established.**
  Operands 0.8, 0.8, 0.8, 1.0, the default diffuse colour, from the same three routines.
  `odsyResetHwShadow` in the kernel also stores this word into the vertex shadow. **inferred** front diffuse.
- `0xc880d031` (slot 8, four operands, opcode 0x31, `libGLcore.so`): **established.**
  Operands 0, 0, 0, 1, the default specular colour, also stored by `odsyResetHwShadow`.
  **inferred** front-face specular.
- `0xc980d032` (slot 9, four operands, opcode 0x32, `libGLcore.so`): **established.**
  Operands 0, 0, 0, 1, the default emission colour, stored by `__glOdysseyInitLighting` and the clip senders. **inferred** front-face emission, the last of
  the front group.
- `0xca80d035` (slot 10, four operands, opcode 0x35, `libGLcore.so`): **established.**
  Operands 0.2, 0.2, 0.2, 1.0, the default ambient colour of the second set, again from `__glOdysseyInitLighting`; **inferred** back-face ambient.
- `0xcb80d036` (slot 11, four operands, opcode 0x36, `libGLcore.so`): **established.**
  Operands 0.8, 0.8, 0.8, 1.0; `odsyResetHwShadow` stores this word too. **inferred** back-face diffuse.
- `0xcc80d037` (slot 12, four operands, opcode 0x37, `libGLcore.so`): **established.**
  Operands 0, 0, 0, 1, also stored by `odsyResetHwShadow`. **inferred** back-face specular.
- `0xcd80d038` (slot 13, four operands, opcode 0x38, `libGLcore.so`): **established.**
  Operands 0, 0, 0, 1, the last of the eight material words, stored by `__glOdysseyInitLighting`; **inferred** back-face emission.

## Slot-16 default words stored to the FIFO

`odsyResetHwShadow` (`odsy_ctxsw.o`) gives vertex slot 16 four default words. No libGLcore routine builds
them, so each entry says only where the kernel stores it; what slot 16 carries is unknown.

- `0xd080c433` (slot 16, one operand, opcode 0x33, `odsy_ctxsw.o`): **established.**
  First of the four slot-16 words, stored at four sites in `odsyResetHwShadow`, the routine that rebuilds the vertex shadow; bit 14 and bit 15 are both set,
  unlike the 0xc0-style slots, and the opcode 0x33 sits in the gap left by the material numbering.
- `0xd080cc34` (slot 16, three operands, opcode 0x34, `odsy_ctxsw.o`): **established.**
  The three-operand word of the same slot, stored right after 0x33 in `odsyResetHwShadow` at four sites.
- `0xd080c439` (slot 16, one operand, opcode 0x39, `odsy_ctxsw.o`): **established.**
  A second one-operand word for slot 16, stored by `odsyResetHwShadow` after the 0x34 word at four sites.
- `0xd080cc3a` (slot 16, three operands, opcode 0x3a, `odsy_ctxsw.o`): **established.**
  The last of the four, stored by `odsyResetHwShadow` at four sites; the pair 0x39 and 0x3a repeats the one and
  three operand shapes of 0x33 and 0x34, which suggests two groups of the same two attributes.

## Words that are not board commands

- `0xdeadbeef` (marker, 0xf operands in the attribute decoding, `libGLcore.so`): **established.**
  A fill pattern, not a command: 165 sites in 15 binaries load it, led by
  `__glOdysseyGetCurrentTexture`, as the value stored into unused slots of a record. Its top byte falls inside the
  attribute family, which is why the scan lists it as a word.
- `0xdeadbabe` (marker, 0xe operands in the attribute decoding): **inferred.**
  A marker in IP35 `odsy_fc_detach` (`odsy_init.o`): the routine stores the 64-bit literal at gp-30664 into a
  per-pipe slot at offset 768 plus 40 times a record bit, writes 1 to board register 0x107c and records 64
  in a second slot. It occurs nowhere else and is an arbitrary pattern outside every word family.


## Raster-state words stored to the FIFO

Each word is `0x10000 | count << 10 | id`, a class-1 register write with its operand count. The senders are
libGLcore's attribute setters (the Odyssey GL driver attribute state assembly unit), which keep a shadow word, rewrite one field and store the block
after the settle group, and the kernel's `odsyRestoreRaster`, which replays the shadow after a lost context.

- `0x0001041e` (block 0x01e, one operand, `libGLcore.so`): **established.**
  The alpha test. Bits 14:12 hold the comparison as the GL enum minus 0x200 and bits 11:0 the reference
  value clamped to 0 to 1 and scaled by 4096; `__glOdyim_AlphaFunc` builds the word from the shadow at context
  +31784, with the shift by 12 and the 4096.0 multiply in its code. `odsyRestoreRaster` replays it from
  hardware-shadow offset 0xb0.
- `0x00010420` (block 0x020, one operand, `libGLcore.so`): **established.**
  The depth test function. `__glOdyim_DepthFunc` rewrites only bits 2:0 of the shadow at context +31792 with the
  GL comparison enum minus 0x200 and stores the whole word; `__glOdysseyClear` stores it as well.
- `0x00010422` (block 0x022, one operand, `libGLcore.so`): **established.**
  The logic operation in bits 3:0, the GL enum minus 0x1500 from `__glOdyim_LogicOp`; the kernel's
  text-port state set-up routine stores the constant for GL_COPY, and the image-chain routines resend it before a pixel pass.
- `0x00010415` (block 0x015, one operand, `libGLcore.so`): **established.**
  The polygon mode: bits 3:2 front face and bits 1:0 back face, each GL enum minus 0x1b00, from
  `__glOdyim_PolygonMode`. `__glOdysseyClear` and `__glOdyim_PolygonOffsetEXT` also store it. Replay reads
  hardware-shadow offset 0x8c.
- `0x00010c48` (block 0x048, three operands, `libGLcore.so`): **established.**
  The line stipple: two operands carry the 16-bit pattern in bits 15:0 and the third the repeat factor minus one,
  clamped to 1 through 256, from `__glOdyim_LineStipple`. `odsyRestoreRaster` replays it from offset 0xcc.
- `0x00010458` (block 0x058, one operand, `libGLcore.so`): **established.**
  The polygon offset: bits 24:0 are a signed depth offset in depth-buffer units clamped to plus or minus 2^24
  and bits 31:25 are kept from the shadow; `__glOdyim_PolygonOffsetEXT` computes it from factor, bias and the
  depth range. Replayed from hardware-shadow offset 0xd8.
- `0x0001081d` (block 0x01d, two operands, `libGLcore.so`): **established.**
  The scissor box as two operands, each a 12-bit field in bits 23:12 and one in bits 11:0; `__glOdyim_Clear` and `__glOdysseyAccumClose` send it and `__glOdysseyValidateScissor` passes the same four fields to ioctl
  0x6f64000d. Replay reads hardware-shadow offset 0xa8.
- `0x00013c4e` (block 0x04e, sixteen operands, `libGLcore.so`): **established.**
  Rows 31 down to 16 of the 32 by 32 polygon stipple, one 32-bit row per operand, written by
  `__glOdysseyConvertStipple`, which reverses the GL row order first; the kernel's `odsy_drawbitmap` sends the
  same block for glyph stipples.
- `0x00013c4f` (block 0x04f, sixteen operands, `libGLcore.so`): **established.**
  Rows 15 down to 0 of the polygon stipple, sent straight after 0x04e by `__glOdysseyConvertStipple` and, for
  glyph bitmaps, by the kernel's `odsy_drawbitmap`; replay reads hardware-shadow offset 0x40.
- `0x0001043f` (block 0x03f, one operand, `libGLcore.so`): **established** word and sender, **inferred** role.
  The stipple mode word, sent before the two pattern blocks from context +31736 by `__glOdysseyConvertStipple`;
  the kernel textport stores the constant 6. The X module picks 6 for glyph bitmaps 1 to 16 pixels wide (2 bytes a row, 64 rows a tile), 4 for 17 to 32 and 5 for 33 and up, with bit 4 for an opaque pattern ([tokens.md](tokens.md), block 0x03f); the board's reading of the field is **inferred** from that.
- `0x0001204b` (block 0x04b, eight operands, `libGLcore.so`): **inferred.**
  The screen mask: four rectangles as minimum and maximum words with x in bits 23:12 and y in bits 11:0.
  `odsyClipPush` (`odsy_clip.o`) stores it with the clip, and the textport's start-up stream sends 0x4ff3ff for
  the first maximum, 1279 by 1023 for its 1280 by 1024 screen.
- `0x0001084a` (block 0x04a, two operands, `libGLcore.so`): **inferred.**
  The line width and point size, one operand each; `__glOdysseyValidateHardware` sends it from the context and
  the kernel textport start-up stream stores 0x80 for both, which would read as 1.0 in a fixed-point
  number with seven fraction bits (inferred from the value alone).
- `0x00010c21` (block 0x021, three operands, `odsy_tport.o`): **established** word and senders.
  The blender block. The text-port state set-up routine stores a control word and then the colour as two packed words, and
  libGLcore's `__glOdysseyValidateHardware` (word built at 0xd9683f0) sends the same block with the equation (bits 15:13) and the two factor codes (bits 12:6 and 5:0) as its first operand, from `glBlendEquationEXT` and `glBlendFunc` (`BUZZ.h` section 4); the colour is the second and third operands only. The textport's fills use the colour as the drawing colour.
- `0x00011023` (block 0x023, four operands, `odsy_tport.o`): **established** word and senders.
  Stored by the text-port state set-up routine twice and by `__glOdysseyValidateContext` in libGLcore, beside the sequencer
  registers 0x22 and 0x23 that choose colour-index or RGB handling (sequencer words below).
- `0x00011017` (block 0x017, four operands, `odsy_tport.o`): **established** word and senders.
  The window descriptor sent when the graphics context or clip changes: four operands copied from context
  +0x969c to +0x96a8 by `__glOdysseyValidateHardware` in libGLcore (the X module's routines copy the same four words from
  their own context at +6948 to +6960), stored once by the text-port state set-up routine and by `odsyRestartContext`.
  `__glOdysseySwapBuffers` ORs bit 23 into the third operand of the last of its three sends.
- `0x00010424` (block 0x024, one operand, `odsy_tport.o`): **established** word and senders, **inferred** role.
  Stored by the text-port state set-up routine, `odsyPushBufferSelect` (`odsy_drawable.o`) and replayed by `odsyRestoreRaster`. `odsyPushBufferSelect` builds the operand as a 4-bit mask copied from bits 0 to 3 of the board record word at +568, except that when the related record's word at +32 has any bit of 0x3c00 set the operand is 12 if any of those four flags is set and 0 otherwise; it sends the word after a settle sequence and also copies the four window-descriptor words (block 0x017) from +6948. The operand is a draw-buffer select (by inference, because no code names the field).
  Geometry, clears and image writes all follow this one mask: a rectangle drawn after `glDrawBuffer(GL_FRONT_AND_BACK)` is sent once and reaches both buffers, while `GL_FRONT` only or `GL_BACK` only lands in one ([measured.md](measured.md) section 11, measured on a V10 and traced in the project's emulator; the exchange of the front and back pairs by pane swap state is in [pixel-paths.md](pixel-paths.md)). **inferred** for the field's role; the bits are front-left, front-right, back-left, back-right (**established** from the library's draw-buffer routine, 0x0d95bad0).

## Edge-flag words stored to the FIFO

- `0x2f00c02e` (no operand, `libGLcore.so`): **established.** The current edge flag set to true.
  `__glOdyim_EdgeFlag` and `__glOdyim_EdgeFlagv` (the Odyssey GL driver vertex API assembly unit) store this word when the flag argument is
  non-zero, and the clipped and unclipped vertex senders in the Odyssey GL driver vertex assembly unit (`RGBSendFc`, `RGBSendClippedFmN`,
  `CISendFc` and their relatives) store it before a vertex whose saved flag is set. The kernel's slot replay
  passes a zero-count word on only when it is this word or the next, ignoring bits 22:16
  (`kernel/driver-functions.md`). In the vendor simulation streams the 1280 x 1024 replay carries seven words with a nonzero bits 22:16 field after the slot select 0x10850 and before 0x10658: 0xc5f2c406 (field 0x72, operand 0x50), 0xc598cc08 (0x18), 0xc592cc0d (0x12), 0xc596d015 (0x16, four operands 1.0), 0xcec6c406 (0x46), 0x305cc02e (0x5c) and 0x2f64c02e (0x64); bit 16 is zero in all of them. What the field means is **unknown**; the kernel masks it only for the edge-flag match (**established** as the stream's content). The edge flag's current-value record holds it as its default (`opengl/opengl.md`).
- `0x3000c02e` (no operand, `libGLcore.so`): **established.** The current edge flag set to false; the same
  senders store it for a zero flag. **traced (driver in IRIS):** glEdgeFlag(GL_FALSE) inside a polygon drawn
  in GL_LINE mode reaches the board as this word before the vertex, and nothing else in the stream differs
  from a polygon with every edge flagged; the edges after the word must be left undrawn for piglit's
  `gl-1.0-edgeflag` to pass, as it does on a V10 (`devices/buzz/measured.md` section 11).

## Framing and synchronisation words stored to the FIFO

- `0x00010019` (block 0x019, no operand, `libGLcore.so`): **unknown: no shipped software or published source depends on it.**
  Word 0x00010019 is the middle word of the settle sequence: a 250 wait with two fillers, then this word, then a 150 wait with four fillers, a zero stored to the settle-needed word at +0x10000 - 26576, and a closing 250 wait. Ten libGLcore routines send it (`__glOdysseyValidateHardware`, `MakeCurrentRead`, `ImageCopyPixelBody`, `OpenPipeMemReference`, `__glOdysseyOpenPMObjReference`, `__glOdysseyOpenPMObjWriteReference`, `__glOdysseySwapBuffers`, `__glOdysseyFlush`, `__glOdysseyFinish` and `__glOdysseySetDrawbuf`), as do the kernel's `odsyClipPush`, `gfP_OdsyClearBuffer`, `odsyRestoreRaster` (two sites), `odsyRestartContext`, `odsyDMAOp`, `odsyPushBufferSelect`, `odsy_mm_obj_xfr_bs` and the textport routines `ODSY_SET_GC` (two sites), `odsy_sboxfi`, `odsy_pnt2i` and `odsy_drawbitmap` (two sites), and forty routines of the X module. The sequence is as described for `__glOdysseyFlush`; other senders vary the number of groups around it. The drivers never read a result after it, so no shipped software or published source depends on what the board does with it. Routes tried: the decompiled libGLcore listing (the Odyssey GL driver pixmap object source unit, the Odyssey GL driver context source unit and the Odyssey GL driver native context source unit), the binary scan, `BUZZ.h` section 5.
- `0x00010046` (block 0x046, no operand, `libGLcore.so`): **inferred.**
  The filler of the settle sequence: two or four copies follow each wait word, sent in about forty libGLcore routines
  and in `odsyInitCfifo` (`odsy_init.o`) just before the microcode download, where the routine waits 2000 us.
  A no-op reading is inferred from the pattern of repeats.
- `0x00010443` (block 0x043, one operand, `libGLcore.so`): **inferred.**
  The wait that opens each settle group; its operand is the count 250 or 150. Built in about forty libGLcore routines
  and in `odsyClipPush`, `gf_OdsyPcxSwap`, `odsyRestartContext` and `odsyDMAOps` of the kernel; read as a wait that
  lets the primitive in flight drain before state lands.
- `0x00014400` (primitive begin, one operand, `libGLcore.so`): **established.**
  Bit 14 set with id 0, one operand: libGLcore stores it from `__glOdyim_Begin` and the clear and clip routines, and the
  kernel from `odsy_drawbitmap`, `odsy_pnt2i`, `gf_OdsyPcxSwap`, `odsyRestoreGfe` and `odsyDMAOps`; the operand is
  the primitive type.
- `0x00014001` (primitive end, no operand, `libGLcore.so`): **established.**
  The matching end word, built in `__glOdyim_End` and `sseyDoTriangleClip`, in `gfP_OdsyClearBuffer`, `odsyDMAOp` and
  the textport paths, and replayed with 0x14400 by `odsyRestoreGfe`; libGLcore flags it to insert a short settle
  group before the next register block.
- `0x00010444` (block 0x044, one operand, `odsy_ctxsw.o`): **unknown: no shipped software or published source depends on it.**
  Word 0x00010444 with operand 0, stored once by `gf_OdsyPcxSwap`, twice by `odsyDMAOps`, including on the DMA error drain (`kernel/kernel.md`), twice by `odsyRestartContext` (one per path, straight after the block 0x000 word it sends), and by libGLcore's `__glOdysseyVertexWARClip`. The drivers never read a result from it, so no shipped software or published source depends on its effect. Routes tried: the binary scan, a literal search of the decompiled libGLcore listing (no store of the word), `BUZZ.h`, `kernel/kernel.md`.
- `0x00010850` (block 0x050, two operands, `odsy_ctxsw.o`): **established.**
  Context select: `gf_OdsyPcxSwap` stores it twice and `odsyRestartContext` once, with operands
  ((slot << 12) AND 0x7f000) OR x OR 0xf and 0 (`BUZZ.h`, context save).
- `0x00010854` (block 0x054, two operands, `odsy_init.o`): **inferred.**
  The memory-protection command of the FIFO set-up: the two operands look like the bottom and top byte addresses of a range of board memory (`BUZZ.h` section 5; the role is established from the 6.5.7 standalone library, which names the block its memory-protect token (bottom above the FIFO's tile area, top the board memory size in bytes; [software-expectations.md](software-expectations.md)), and unknown from the 6.5.30 binaries). `odsyInitCfifo` (`odsy_init.o`) sends the word first, then the operands 0 and 0x0fffffff, then five doubleword stores, each store followed by a `sync`. The 6.5.30 code sends the constants 0 and 0x0fffffff.
- `0x00010658` (block 0x258, one operand, `odsy_dma.o`): **established.**
  Sent before a rectangle copy by `odsyCopyRectBody` and five other X-module routines (`odsyCopyRectSingleBuffer..F`, `odsyCopySDRAM..AB`, `odsyDrawImageDMA..H`, `odsyReadDeepImage..GE`, `odsyReadImage`), by libGLcore's `ImageCopyPixelBody`, `__glOdysseyImageMovePixelsDMAtoGfx` (two sites), `OpenPipeMemReference`, `__glOdysseyOpenPMObjReference` and `__glOdysseyOpenPMObjWriteReference`, and by the kernel's `odsyDMAOps`, `odsyDMAOp` (two sites) and `odsyRestartContext` (two sites). The operand is 0x00120000 at every site read, except that `odsyRestoreRaster` sends 0x00110000; the X-module sites in `odsyReadImage` and `odsyReadDeepImage..GE` were not read for their operand.
- `0x00010a5a` (block 0x25a, two operands, `odsy_dma.o`): **established.**
  The tag write-back block: operand 0 is a slot number ORed with 0x8000 (the halfword's host address is the sync buffer base plus twice the slot, [DMA](../dma/README.md)) and operand 1 a 16-bit tag. Built by
  `__glOdyGetFromHardware`, `__glOdysseyFinish`, the pipe-memory object closes and the kernel's `odsyDMAOp` and `odsyDMAOps`.
  **inferred** that the board writes the tag to that location when it reaches the word.
- `0x00010840` (block 0x040, two operands, `odsy_clip.o`): **established.**
  Part of the clip push: `odsyClipPush` stores it twice with a doubleword holding the board record's word and a
  drawable word, and `__glOdysseySetDrawbuf`, `__glOdysseySwapBuffers` and `__glOdysseyFinish` build it in
  libGLcore.
- `0x00010841` (block 0x041, two operands, `odsy_clip.o`): **established.**
  The drawable origin: `gf_OdsyValidateClip` fills the low 13 bits of its two operands from the draw
  drawable's x and y, and `odsyClipPush` stores the word; `__glOdysseyImageMovePixelsCopy` and
  `__glOdysseyFinish` send it in libGLcore.

## Sequencer register words stored to the FIFO

A sequencer word is `(reg << 24) | 0x8000 | enc(value)`, where `enc(v)` is the low ten bits of v with higher bits moved up
to bit 23 ([`ucode/buzz_isa.md`](../../software/ucode/buzz_isa.md)), so bit 23 adds 1024 to the value. The host never reads these registers back.

- `0x22008000` (register 0x22, value 0, `odsy_tport.o`): **inferred.**
  The text-port state set-up routine stores it twice in the textport's state set-up, and the X module sends 0 here before RGB drawing
  (`opengl/opengl.md`); every site that sends an RGB colour word pairs it with this register at 0 and with 0x23 at
  2, so register 0x22 reads as half of a colour-handling mode pair. What the pair selects on the board is **unknown: no shipped software or published source depends on it**. **Test that settles it:** find the microcode routine that reads registers 0x22 and 0x23 ([`ucode/buzz_isa.md`](../../software/ucode/buzz_isa.md)) and what it chooses on their values.
- `0x22008001` (register 0x22, value 1, `odsy_tport.o`): **inferred.**
  `odsy_color` stores it before it sets a colour index: the pair with `0xc580c406` at every sender makes value 1 the
  index-colour setting of the mode register that RGB drawing holds at 0.
- `0x23008002` (register 0x23, value 2, `libGLcore.so`): **inferred.**
  The RGB-side value of the second mode register: the X module sends 2 here before RGB drawing and the GL
  context default for this register, stored by `__glOdysseyInitDefaultValues`, is 2 ([`ucode/buzz_isa.md`](../../software/ucode/buzz_isa.md)). No routine in the scanned kernel objects builds this
  word, so the entry rests on `odyssey.so` and libGLcore sites.
- `0x23008003` (register 0x23, value 3, `odsy_tport.o`): **inferred.**
  Stored by `odsy_color` beside 0x22008001; with it the index-colour pair is (1, 3) at every sender of the index
  colour word.
- `0x2600807f` (register 0x26, value 127, `odsy_init.o`): **established** word and sender.
  Stored by `odsyInitCfifo` before the microcode load. What register 0x26 limits is **unknown**. **Test that settles it:** find the microcode routine that reads register 0x26 and the quantity it compares with 127 ([`ucode/buzz_isa.md`](../../software/ucode/buzz_isa.md), "Sequencer registers"). It is not a routine
  address; 127 only coincides with an entry number in `AddProgram`'s lists.
- `0x27008000` (register 0x27, value 0, `odsy_init.o`): **established.**
  Sets the instruction write address to 0. `odsyInitCfifo` stores it before the first of 2048 six-word records of the
  transform microcode, and `odsyDownloadUcode` (`odsy_ucode.o`) stores the same register with its own start for
  later partial loads.
- `0x278083ff` (register 0x27, value 2047, `odsy_ctxsw.o`): **established.**
  `odsyRestartContext` stores it among its last register writes, parking the instruction write address at the last
  slot of the instruction RAM, which the loaders never write. The reason the restart does this is unknown.
- `0x28008000` (register 0x28, value 0, `odsy_ctxsw.o`): **inferred.**
  `odsyRestoreXform` stores it twice while it replays the transform state; register 0x28 reads as the list
  slot pointer of the program list, here at its first slot.
- `0x280080ff` (register 0x28, value 255, `odsy_ctxsw.o`): **inferred.**
  The list slot pointer parked at 255, sent by `odsyRestartContext` beside the 2047 write-address word; whether 255 is the last slot or a null
  marker is unknown. The scan finds no sender in the scanned routine names, only the constant's sites.
- `0x2900812f` (register 0x29, value 303, `odyssey.so`): **established.**
  A routine entry: `__glOdysseyImageMovePixelsCopy` stores the constant 303 to a context word and then sends this
  word, so record 303 of `buzz_xform.bin` starts a 17-record routine ([`ucode/buzz_routines.md`](../../software/ucode/buzz_routines.md)).
- `0x2900819a` (register 0x29, value 410, `odsy_ctxsw.o`): **established.**
  Sent by `odsyRestoreXform` around a data load: lighting sets register 0x32 to 24, sends `0x8e809015` with four floats
  and runs entry 410 so that records 410 to 417 store them at data address 24; the kernel's restore sends the same
  entry.
- `0x29808062` (register 0x29, value 1122, `libGLcore.so`): **inferred.**
  The 4103 patch's libGLcore sends it from `__glOdysseySetProgram`; the older kernel copy of the program has records
  from 891 on 99 lower, and 1221 minus 99 is 1122, so this is the same one-record routine as 1221.
- `0x298080c5` (register 0x29, value 1221, `libGLcore.so`): **established.**
  Routine 1221 of `buzz_xform.bin`, a single-record routine, sent by `__glOdysseyValidateProgram` and
  `__glOdysseySetProgram` (the program module) as the program-entry word.
- `0x2e008380` (register 0x2e, value 896, `odsy_init.o`): **established** word and senders.
  Stored by `odsyInitCfifo` before the microcode load and by the GL context default
  (`__glOdysseyInitDefaultValues`) with the same value 896. What register 0x2e holds is **unknown**
  ([`ucode/buzz_isa.md`](../../software/ucode/buzz_isa.md), "Sequencer registers"). **Test:** read the microcode routines in `software/ucode/disasm/buzz_xform.lst` and `buzz_ucode_kernel.lst` for the instructions that consume sequencer register 0x2e and name what the value 896 is compared against. It is not a routine address, which is
  why it does not move with the 99-record insertion.
- `0x3000c02e` (register 0x30, value 46, `odsy_ctxsw.o`): **established.**
  Bits 15:14 are 11, unlike the sequencer words above, and this is the edge-flag-false word of [edge-flag words](#edge-flag-words-stored-to-the-fifo): sequencer registers 0x2f and 0x30 are read as the set and reset of the edge flag ([`ucode/buzz_isa.md`](../../software/ucode/buzz_isa.md), "Sequencer registers"; **inferred**). `odsyResetHwShadow`, `odsyRestoreGfe` (four sites), `odsyRestoreVB`
  (seventeen sites) and `odsyRestoreVertex` use it as the count-0 word that must end a replayed vertex; libGLcore sends
  its twin `0x2f00c02e` at 26 clipped-vertex sites.
- `0x31008000` (register 0x31, index 0, `odsy_ctxsw.o`): **established.**
  The first group start of the 512-word table behind register 0x31 in the full-replay loop of `odsyRestoreXform`, which sends
  the 16-word block `0x9080bda2` after each index; no scanned routine name builds this exact word.
- `0x310080f0` (register 0x31, index 240, `libGLcore.so`): **established.**
  `__glOdysseyInitLighting` stores it as the table index before a four-word block `0x908091bb` of zero floats.
- `0x310080f4` (register 0x31, index 244, `libGLcore.so`): **established.**
  The same four-word block of zeros at the next group of four, from `__glOdysseyInitLighting`.
- `0x31008140` (register 0x31, index 320, `odsy_clip.o`): **established.**
  `odsyClipPush` stores it; 320 is one of the two group starts, with 480, that the kernel's 30-group save loop skips.
- `0x310081e0` (register 0x31, index 480, `libGLcore.so`): **established.**
  `__glOdysseyValidateContext` stores it; 480 is the second skipped start of the kernel's save loop, so the host
  writes the group the kernel does not save.
- `0x32008018` (register 0x32, value 24, `odsy_ctxsw.o`): **inferred.**
  Sent by `odsyRestoreXform` and by libGLcore's lighting code before a data load; 24 is the data-memory
  address the following words fill, and lighting resets the register to 0 afterwards.
- `0x34008000` (register 0x34, index 0, `odsy_ctxsw.o`): **established.**
  Opens the 68-word table replay: `odsyRestoreXform` and `odsyRestartContext` store index 0 and then block
  `0x9080bdc8` with 16 words from the hardware shadow.
- `0x34008010` (register 0x34, index 16, `odsy_ctxsw.o`): **established.**
  Index 16 of the 68-word table, stored by `odsyRestoreXform` before block `0x908091df` with 4 words, the second block of the table.
- `0x34008014` (register 0x34, index 20, `odsy_ctxsw.o`): **established.**
  Index 20, the fifth block of the full replay in `odsyRestoreXform`.
- `0x34008024` (register 0x34, index 36, `odsy_ctxsw.o`): **established.**
  Index 36, the third block of the full replay, which carries 16 words in `odsyRestoreXform`.
- `0x34008034` (register 0x34, index 52, `odsy_ctxsw.o`): **established.**
  Index 52, the fourth block of the full replay in `odsyRestoreXform`.
- `0x35008000` (register 0x35, value 0, `libGLcore.so`): **established** word and sender, **inferred** role.
  The colour-material copy enable of register 0x35 ([`ucode/buzz_isa.md`](../../software/ucode/buzz_isa.md) names it that way, and gives the context default 0). `ValidateColorMaterial` (`software/opengl/decomp/ODYSSEY/ody_attrib.c`) stores the word with the value it computes when the flag at context +0xC94 is set, and records the same value at context +0xa228. The default-state routine `__glOdysseyInitDefaultValues` (the context module) sends the word with the zeroed +0xa228 word, so the default value is 0.

## GLX request-code words stored by libGL (not command words)

These words are not FIFO commands. `libGL.so` (the IP30 build under `usr/gfx/arch/IP30ODSY`) stores each into byte +4 of an X protocol request after setting request byte +1 to 16 or 17 (`X_GLXVendorPrivate`, `X_GLXVendorPrivateWithReply`), so the number is a GLX opcode. The names come from the numbering of the public GLX protocol header (X.Org `glxproto.h`) and are **inferred**; the store address and the routine that the symbol table puts it in are **established**, and where the symbol is an exported stub next to the real routine that is said so.

- `0x00010001` (GLX vendor-private code, `libGL.so`): **inferred.**
  The `ori` that completes the constant is at 0x0d824468, inside the code the symbol table attributes to
  `glXGetCurrentReadDrawableSGI`. By the header numbering it is `X_GLXvop_MakeCurrentReadSGI`, the request
  that makes a context current with separate draw and read drawables.
- `0x00010002` (GLX vendor-private code, `libGL.so`): **inferred.**
  The `ori` that completes the constant is at 0x0d824c74, inside the code the symbol table attributes to
  `glXCreateGLXVideoSourceSGIX`. By the header numbering it is `X_GLXvop_CreateGLXVideoSourceSGIX`,
  creating a video-source object on the server.
- `0x00010003` (GLX vendor-private code, `libGL.so`): **inferred.**
  The `ori` that completes the constant is at 0x0d82491c, inside the code the symbol table attributes to
  `glXDestroyGLXVideoSourceSGIX`. By the header numbering it is `X_GLXvop_DestroyGLXVideoSourceSGIX`,
  destroying that video-source object.
- `0x00010004` (GLX vendor-private code, `libGL.so`): **inferred.**
  The `ori` that completes the constant is at 0x0d8382dc, inside the code the symbol table attributes to
  `glXGetCurrentDrawableEXT`. By the header numbering it is `X_GLXvop_GetFBConfigsSGIX`, listing a
  screen's framebuffer configurations; the routine that holds the store is an unnamed one that follows the
  exported stub, with a loop over 32-byte configuration records.
- `0x00010005` (GLX vendor-private code, `libGL.so`): **inferred.**
  The `ori` that completes the constant is at 0x0d80fc3c, inside the code the symbol table attributes to
  `glXMakeCurrentReadSGI`. By the header numbering it is `X_GLXvop_CreateContextWithConfigSGIX`, creating
  a context from a framebuffer configuration.
- `0x00010006` (GLX vendor-private code, `libGL.so`): **inferred.**
  The `ori` that completes the constant is at 0x0d827720, inside the code the symbol table attributes to
  `glXCreateGLXPixmapWithConfigSGIX`. By the header numbering it is
  `X_GLXvop_CreateGLXPixmapWithConfigSGIX`, creating a GLX pixmap tied to a framebuffer configuration.
- `0x00010007` (GLX vendor-private code, `libGL.so`): **inferred.**
  The `ori` that completes the constant is at 0x0d823ca4, inside the code the symbol table attributes to
  `glXCreateGLXPbufferSGIX`. By the header numbering it is `X_GLXvop_CreateGLXPbufferSGIX`, creating an
  off-screen pixel buffer.
- `0x00010008` (GLX vendor-private code, `libGL.so`): **inferred.**
  The `ori` that completes the constant is at 0x0d8214e0, inside the code the symbol table attributes to
  `glXDestroyGLXPbufferSGIX`. By the header numbering it is `X_GLXvop_DestroyGLXPbufferSGIX`, destroying a
  pixel buffer.
- `0x00010009` (GLX vendor-private code, `libGL.so`): **inferred.**
  The `ori` that completes the constant is at 0x0d820e18, inside the code the symbol table attributes to
  `glXSelectEventSGIX`. By the header numbering it is `X_GLXvop_ChangeDrawableAttributesSGIX`, changing a
  drawable's attributes, which is how an event mask is selected on a pixel buffer.
- `0x0001000a` (GLX vendor-private code, `libGL.so`): **inferred.**
  The `ori` that completes the constant is at 0x0d821064, inside the code the symbol table attributes to
  `__glXGetDrawableAttributes`. By the header numbering it is `X_GLXvop_GetDrawableAttributesSGIX`,
  reading a drawable's attributes back.
- `0x0001000b` (GLX vendor-private code, `libGL.so`): **inferred.**
  The `ori` that completes the constant is at 0x0d839934, inside the code the symbol table attributes to
  `glXJoinSwapGroupSGIX`. By the header numbering it is `X_GLXvop_JoinSwapGroupSGIX`, joining a drawable
  to a swap group.
- `0x0001000c` (GLX vendor-private code, `libGL.so`): **inferred.**
  The `ori` that completes the constant is at 0x0d839a60, inside the code the symbol table attributes to
  `glXBindSwapBarrierSGIX`. By the header numbering it is `X_GLXvop_BindSwapBarrierSGIX`, binding a
  drawable to a swap barrier.
- `0x0001000d` (GLX vendor-private code, `libGL.so`): **inferred.**
  The `ori` that completes the constant is at 0x0d839b90, inside the code the symbol table attributes to
  `glXQueryMaxSwapBarriersSGIX`. By the header numbering it is `X_GLXvop_QueryMaxSwapBarriersSGIX`, asking
  the server how many swap barriers a screen supports.
- `0x0001000e` (GLX vendor-private code, `libGL.so`): **inferred.**
  The `ori` that completes the constant is at 0x0d83a548, inside the code the symbol table attributes to
  `glXQueryHyperpipeNetworkSGIX`. By the header numbering it is `X_GLXvop_QueryHyperpipeNetworkSGIX`,
  listing the hyperpipe network.
- `0x0001000f` (GLX vendor-private code, `libGL.so`): **inferred.**
  The `ori` that completes the constant is at 0x0d83aca8, inside the code the symbol table attributes to
  `glXQueryHyperpipeConfigSGIX`. By the header numbering it is `X_GLXvop_QueryHyperpipeConfigSGIX`,
  querying one hyperpipe configuration.
- `0x00010010` (GLX vendor-private code, `libGL.so`): **inferred.**
  The `ori` that completes the constant is at 0x0d83a880, inside the code the symbol table attributes to
  `glXHyperpipeConfigSGIX`. By the header numbering it is `X_GLXvop_HyperpipeConfigSGIX`, installing a
  hyperpipe configuration.
- `0x00010011` (GLX vendor-private code, `libGL.so`): **inferred.**
  The `ori` that completes the constant is at 0x0d83aafc, inside the code the symbol table attributes to
  `glXDestroyHyperpipeConfigSGIX`. By the header numbering it is `X_GLXvop_DestroyHyperpipeConfigSGIX`,
  destroying a hyperpipe configuration.
- `0x00010000` (constant 0x10000, `libGL.so`): **inferred.**
  Not a command: 37 sites in 25 binaries, led by `glXSwapIntervalSGI` in libGL, load a 64 KB value with `lui` as an
  address offset or mask, the usual way MIPS code builds the constant. It lies one step below the GLX vendor-private
  numbers (0x10001 upwards), which is why the word scan lists it.

## Texture, post-filter and level-descriptor words stored to the FIFO

- `0x00011c16` (block 0x016, seven operands, `libGLcore.so`): **established.**
  The texture mode block, TEXMODE0 to TEXMODE6, sent by `__glOdysseyValidateHardware` when the texture dirty bit
  0x200 is set. The setters (`__glOdysseyTextureSetMinFilter`, `SetSWrap` and their neighbours) rewrite single
  fields of the texture object's shadow; the kernel replays the block from hardware-shadow offset 0x14c in
  `odsyRestoreRaster`. Field layouts are in `BUZZ.h` section 2.
- `0x0001141b` (block 0x01b, five operands, `libGLcore.so`): **established.**
  The texture environment block, sent from `__glOdysseyValidateHardware` when dirty bit 0x100 is set; word 0
  bits 2:0 take the environment mode (replace 1, modulate 2, decal 3, from `__glOdysseyTextureSetOp`). Replayed from
  hardware-shadow offset 0x138 by `odsyRestoreRaster`.
- `0x00011013` (block 0x013, four operands, `libGLcore.so`): **established.**
  The level-of-detail limits: operands 0 and 1 are the S and T biases and 2 and 3 the minimum and maximum LOD, each
  a 14-bit two's-complement value with eight fraction bits from `floatToS58_Clamp`. `__glOdysseyValidateHardware`
  sends it when dirty bit 0x4000 is set, and `odsyRestoreRaster` replays it from offset 0x1bac.
- `0x00010c3e` (block 0x03e, three operands, `libGLcore.so`): **established.**
  The texture offset block, sent when dirty bit 0x8000 is set. The only writer of its source words
  (`SetTexOffsetValues`) zeroes them for any border value, so the driver always sends three zero operands; the
  kernel replays it from offset 0x11f4. What the fields select is unknown.
- `0x00012030` (block 0x030, eight operands, `libGLcore.so`): **established.**
  The first of four eight-operand post-filter blocks 0x030 to 0x033, each a scale and bias pair in signed 3.12
  per colour channel; mode 1 of the post-filter mode word sends all four from the image-processing state
  (`__glOdysseyValidateHardware`), and `odsyRestoreRaster` replays them from hardware-shadow offset 0x1174.
- `0x00012031` (block 0x031, eight operands, `libGLcore.so`): **established.**
  Second of the four mode-1 post-filter blocks, sent straight after 0x030 with the next eight words of the
  shadow region; the kernel's `odsyRestoreRaster` sends it twice, once in each replay path.
- `0x00012032` (block 0x032, eight operands, `libGLcore.so`): **established.**
  Third of the four mode-1 post-filter blocks, again from `__glOdysseyValidateHardware` and replayed twice by `odsyRestoreRaster`.
- `0x00012033` (block 0x033, eight operands, `libGLcore.so`): **established.**
  Fourth and last of the mode-1 post-filter blocks, following 0x032 in `__glOdysseyValidateHardware`
  and in both replay paths of `odsyRestoreRaster`.
- `0x0001203b` (block 0x03b, eight operands, `libGLcore.so`): **established.**
  The mode-2 post-filter layout: one set of eight words from context 0x8cec, which `__glOdysseyTextureActivate`
  writes after copying the texture object's post-filter scale and bias, so texture post-filtering goes to this block.
  `odsyRestoreRaster` replays it.
- `0x0001083d` (block 0x03d, two operands, `odsy_ctxsw.o`): **established.**
  The mode-3 post-filter layout: two words (a scale of 1.0 as 0x1000 and a bias of 0, the identity) that the context's
  default-state routine writes; `odsyRestoreRaster` replays it. No libGLcore routine builds the word by name,
  so the sender evidence is the kernel replay only.
- `0x00013c28` (block 0x028, sixteen operands, `libGLcore.so`): **established.**
  First of the four sixteen-operand blocks 0x028 to 0x02b that `__glOdysseyValidateHardware` sends from the
  64-word shadow region at context 0x1070, `odsyRestoreRaster` replaying them from hardware-shadow offset 0x1070. What
  the sixteen words hold is unknown; the size suggests a 4 by 4 matrix per block.
- `0x00013c29` (block 0x029, sixteen operands, `libGLcore.so`): **established.**
  Second of the four sixteen-operand blocks, from the next sixteen words of the shadow region, in
  `__glOdysseyValidateHardware` and twice in `odsyRestoreRaster`; contents unknown.
- `0x00013c2a` (block 0x02a, sixteen operands, `libGLcore.so`): **established.**
  Third of the four sixteen-operand blocks, sent after 0x029 in `__glOdysseyValidateHardware`; contents unknown.
- `0x00013c2b` (block 0x02b, sixteen operands, `libGLcore.so`): **established.**
  Fourth of the sixteen-operand set, ending the mode in which the 64 shadow words go out as four blocks, from
  `__glOdysseyValidateHardware`; contents unknown.
- `0x0001103a` (block 0x03a, four operands, `odsy_ctxsw.o`): **established** word and replay sender; contents unknown.
  The four-word layout of the same 64-word region, chosen by the mode word at 0x106c of the shadow (3 selects this one);
  libGLcore sends it only from the context module and the kernel's `odsyRestoreRaster` replays it. Contents unknown.
- `0x00013c38` (block 0x038, sixteen operands, `odsy_ctxsw.o`): **established.**
  The one-block layout of the 64-word region: mode 2 sends all sixteen words as a single block. Built in
  `odsyRestoreRaster`; libGLcore's `__glOdysseyValidateHardware` has the same constant. Contents unknown.
- `0x00010ebc` (block 0x2bc, three operands, `libGLcore.so`): **established.**
  Level descriptor 60 of the 64-entry level table (0x280 + 60), a block `DownsampleTextureThruHW` and
  `__glOdysseyImageMovePixelsTexture` fill and send to render into a texture level; `__glOdysseyGetCurrentTexture` also builds it.
  Word 0 is the board address of the level, word 1 the pitch in tiles (inferred, `buzz/README.md`).
- `0x00011a50` (block 0x250, six operands, `libGLcore.so`): **unknown: no shipped software or published source depends on it.**
  Word 0x00011a50 carries six operands from the context at +0x10000 - 26796, sent by `__glOdysseyInitDefaultValues` (`software/opengl/decomp/ODYSSEY/ody_context.c`) and `__glOdysseyValidateFragment` (the Odyssey GL driver fragment source unit) straight after block 0x007 with operand 0, the six operands being the context words at +0x10000 - 26796 to +0x10000 - 26776 in both. The drivers never read a result from it, so no shipped software or published source depends on what the six words set. Routes tried: the binary scan, the decompiled listings (the Odyssey GL driver fragment source unit and the Odyssey GL driver context source unit), `BUZZ.h`, `buzz/README.md`.

## Validator-only raster blocks stored to the FIFO

`__glOdysseyValidateHardware` (the Odyssey GL driver context assembly unit) tests a dirty word at context +0x10000 + 26976 bit by bit and,
for each bit set, sends the settle group and then one block from its shadow; the kernel's `odsyRestoreRaster` replays
the same blocks after a lost context.

- `0x00010404` (block 0x004, one operand, `libGLcore.so`): **established** word and senders; bit roles **inferred** ([tokens.md](tokens.md)).
  The raster enable word, one bit or small field per fragment operation, from context +31740 when dirty bit 1 is set:
  bit 0 point smoothing, 1 line smoothing, 2 polygon smoothing, 3 and 4 line and polygon stipple, 5 to 7 polygon offset
  for points, lines and fill, 8 cull enable with 9 and 10 for back and front, 11 two-sided lighting, 12 flat shading,
  14 alpha test, 15 stencil test, 16 depth test, 17 blending, 18 dither, 19 and 20 index and colour logic op, 22 fog,
  23 clockwise front face. The setters are `__glOdyim_Enable`, `__glOdyim_CullFace` and `__glOdyim_ShadeModel`; the
  kernel textport's state set-up routine stores the word with the constant its own drawing needs.
  *Culling enabled with no face selected* (bit 8 set, bits 10:9 both clear): **established** that no shipped software sends
  it. Bit 8 is set only by the `GL_CULL_FACE` case of `__glOdyim_Enable` (0xd956bc0) and cleared by the same case of
  `__glOdyim_Disable`. Bits 10:9 are written only by `__glOdyim_CullFace` (0xd95b690), which stores 01 (back), 10 (front)
  or 11 and raises `GL_INVALID_ENUM` for any other face, and a new context starts at 01 after
  `__glOdysseyInitDefaultValues` (0xd969ac0). `PopAttributes` restores the saved word under mask 0x5fe1df, which can
  bring back bit 8 but not 10:9. All 143 stores to +0x7bfc (31740) in the N32 library were listed; the only immediate
  mask that clears any of bits 10:9 is the one in `__glOdyim_CullFace`. Stores that take their mask from a register
  (image and accumulation paths that save and put back whole words) restore a word the routines above wrote, which is
  **inferred**. The X module's pixel-mode switch sends the word with bits 19 or 20 and 15 only
  (`xsgi/odyssey-so-reads.md`).
  **Unknown**: what the board does with bit 8 and 00 in 10:9. Reading 10:9 as separate back and front selectors (11 is
  `GL_FRONT_AND_BACK`) suggests nothing is culled, **inferred**; "keep the previously selected face" has no software
  behind it. Routes tried: every store above, both microcode images (no culling step is recorded in
  [buzz_isa.md](../../software/ucode/buzz_isa.md)), the diagnostics' command streams (their 0x004 values, [raster.md](raster.md), never have bit 8), the IRIX
  source (its standalone Odyssey code never sends the word's cull bits). Would be settled by drawing a back-facing
  triangle with the word's bit 8 set and 10:9 clear and reading it back.
- `0x00010405` (block 0x005, one operand, `libGLcore.so`): **established.**
  The transform and texture path selection, from context +31744 when dirty bit 2 is set: bits 2:0 are the user clip planes as
  a thermometer code from `__glOdysseyValidateClipPlanes`, bits 5:3 the active texture target (1-D, 2-D, 3-D) from
  `__glOdysseyValidateTextureState`, bit 25 the perspective-texture flag that `AddProgram` writes, and bits 15:13 and 19
  the interpolated-colour count from `__glOdysseyValidateFragment`.
- `0x00010406` (block 0x006, one operand, `libGLcore.so`): **established.**
  Bits 5:0 are the index of the first texture level descriptor the texture unit reads, from context +32736 when dirty
  bit 11 is set. `__glOdysseyTextureActivate` writes 0 for level 0, and `DownsampleTextureThruHW` writes 60 so
  its draw reads descriptor 60; `odsyRestoreRaster` replays the word from hardware-shadow offset 0x468.
- `0x00010407` (block 0x007, one operand, `libGLcore.so`): **established** word and senders.
  Built in `ValidateFragmentLightColor`, `__glOdysseyInitDefaultValues` and `__glOdysseyValidateFragment`. Its one operand is an index from 0 to 7. `odsyRestoreRaster` replays it eight times, with operands 7 down to 0, and each is followed by the six-operand word for block 0x250 plus that index (0x257 down to 0x250), whose operands come from the context's hardware shadow at +7132 plus 24 bytes per index. `__glOdysseyInitDefaultValues` and `__glOdysseyValidateFragment` send operand 0 straight before block 0x250, and `ValidateFragmentLightColor` (the lighting module) sends a register index before a word it forms as 0x11800 or the index plus 592 (0x250). What the eight entries hold is unknown.
- `0x0001041f` (block 0x01f, one operand, `libGLcore.so`): **established.**
  Sent by `__glOdysseyClear` twice and by `__glOdysseyValidateHardware`; `odsyRestoreRaster` replays it from hardware-shadow offset
  0xb4 beside 0x01e, 0x020 and 0x058. It carries the stencil function, reference, mask and three operations (**inferred**, [raster-reference.md](raster-reference.md#stencil)).
- `0x00010452` (block 0x052, one operand, `libGLcore.so`): **established.**
  The write masks, from context +31836 when dirty bit 7 is set: bits 11:0 the colour-index write mask, 19:12 the
  stencil write mask (zero when the visual has no stencil), bits 20 to 23 red, green, blue and alpha write enables, and bit 24
  the depth write enable. The setters are `__glOdyim_IndexMask`, `__glOdyim_StencilMask`, `__glOdyim_ColorMask` and
  `__glOdyim_DepthMask`.
- `0x00010451` (block 0x051, one operand, `libGLcore.so`): **established.**
  One operand from context +0x10000 - 26984, sent when dirty bit 24 is set: `__glOdysseyValidateMatrixComb` sets bit 0 when
  the vertex pre-clip class is 2 or 3 and bit 1 when the far depth-range value is below the near one. **inferred**
  that bit 1 marks a reversed depth range and bit 0 tells the transform engine to pre-clip vertices.
- `0x00011847` (block 0x047, six operands, `libGLcore.so`): **established.**
  Six operands from context +0x10000 - 26868 onward when dirty bit 13 is set. `__glOdysseyInitDefaultValues` zeroes them
  and no other store in libGLcore, the X module or the kernel writes them, so the board receives only zeros here;
  what they set is unknown.
- `0x0001181a` (block 0x01a, six operands, `libGLcore.so`): **established.**
  The fog block from context +31752 when dirty bit 3 is set: operands 0 and 1 hold the fog colour as 12-bit red, green,
  blue and alpha scaled by 4096 (`__glOdyim_Fogfv`), operands 2 to 5 the fog function coefficients that
  `__glOdysseyValidateFog` rebuilds for GL_EXP, GL_EXP2 and GL_LINEAR. **inferred** that the board evaluates the fog
  factor from eye depth with them.
- `0x00010c1c` (block 0x01c, three operands, `libGLcore.so`): **established.**
  The fragment light model from context +0x10000 - 27268 when dirty bit 23 is set: operands 0 and 1 carry the model's
  ambient colour scaled by 4096 (`__glOdyim_FragmentLightModelfvSGIX`), and the low bits of operands 1 and 2 the
  colour-material selection that `ValidateFragmentColorMaterial` sets (inferred).
- `0x00010456` (block 0x056, one operand, `libGLcore.so`): **established.**
  Built by `__glOdyim_PolygonOffsetEXT`, `__glOdysseyFindWindowSize` and `__glOdysseyValidateContext`; replayed from
  hardware-shadow offset 0x1cb0 by `odsyRestoreRaster`. Bits 11:0 take the context's window height (**inferred**, [registers.md](registers.md); [libglcore-odyssey-reads.md](../../software/opengl/libglcore-odyssey-reads.md), the window-moved routine); the other bits are unknown.
- `0x00010457` (block 0x057, one operand, `libGLcore.so`): **established.**
  Sent only at context set-up, straight after blocks 0x023 and 0x056, with the operand 13 (0xd) from the context word at +0x982c, and replayed from hardware-shadow offset 0x1cb4 by `odsyRestoreRaster`;
  the register's field layout is unknown.
- `0x00010842` (block 0x042, two operands, `libGLcore.so`): **established.**
  Built by `__glOdysseyImageChainAddOpAcceptSignedDataFromHost` twice and `__glOdysseyImageChainFree`, so it belongs to the
  image-processing chain set-up; replayed from hardware-shadow offset 0x1ca4. Its fields are unknown.
- `0x00010845` (block 0x045, two operands, `odyssey.so`): **established.**
  The X module sends it in `odsyGammaFit`, with an operand equal to a float result truncated and clamped to 255 and the
  constant 30463 (0x76ff), and in `odsyInitDefaultHW` with two words from the screen set-up; no libGLcore or kernel
  routine builds it. What the two operands set is unknown.
- `0x00011453` (block 0x053, five operands, `libGLcore.so`): **established.**
  The rectangle-copy block: `odsyCopyRectBody` sends it after sync with five operands from context +6964 to +6980,
  and `__glOdysseyImageMovePixelsCopy`, `__glOdysseyImageMovePixelsDMAtoGfx` and the image-chain routines send it before
  pixel passes. Replayed from hardware-shadow offset 0x1b34.
- `0x00013c4d` (block 0x04d, sixteen operands, `libGLcore.so`): **established.**
  A third sixteen-word bitmap beside the polygon stipple halves 0x04e and 0x04f, sent by
  `__glOdyim_FragmentLightModeliSGIX` and `__glOdyim_Materialf` and replayed from hardware-shadow offset 0xf8 by `odsyRestoreRaster`.
  What it holds is unknown.
- `0x0001044c` (block 0x04c, one operand, `libGLcore.so`): **established.**
  Sent by `__glOdysseyValidateContext` and replayed from hardware-shadow offset 0x1cac by `odsyRestoreRaster`; the
  field layout is unknown.
- `0x00010018` (block 0x018, no operand, `odsy_ctxsw.o`): **unknown: no shipped software or published source depends on it.**
  Word 0x00010018 takes no operand. It is built in `odsyRestoreRaster` and `odsy_mm_obj_xfr_bs`, and in libGLcore's `__glOdysseyValidateHardware` (`software/opengl/decomp/ODYSSEY/ody_context.c`), ahead of memory-object transfers. `odsy_mm_obj_xfr_bs` sends it after its `odsyDMAWait` call, between two settle groups; `odsyDMAWait` itself sends no command word. The drivers never read a result from it, so no shipped software or published source depends on its effect. Routes tried: the binary scan, the decompiled libGLcore listing, `BUZZ.h`, `buzz/README.md`.
- `0x00010400` (block 0x000, one operand, `libGLcore.so`): **unknown: no shipped software or published source depends on it.**
  Word 0x00010400 with one operand, stored by the kernel's `odsyRestartContext` (`odsy_ctxsw.o`). The decompiled libGLcore listing has no literal store of it: `__glOdyim_Hint` (`software/opengl/decomp/ODYSSEY/ody_attrib.c`) sets bit 0x400 of the context dirty word at +16964 instead. The drivers never read a result from it, so no shipped software or published source depends on the operand's layout or its effect. Routes tried: the binary scan, the decompiled listing search, `BUZZ.h`, `buzz/README.md`.

## Block ids 0x000 to 0x011 that are not board registers

The scan builds the word 0x1000n from a `lui` of 1 and an `ori`, which is also how MIPS code sets bit n of a word
in the context. In `__glOdyim_BlendFunc` (`libGLcore.so`, 0x0d95d6f4 to 0x0d95d718) the `lui` reg is reloaded from the
dirty word at context +0x10000 + 26976, the `ori` sets bit 0 of it and the result is stored back, so for the low
ids these words are dirty-bit updates, not FIFO words. The same `ori` shape also builds the GLX vendor-private codes of
`libGL.so` (see the GLX section above); each entry says which reading its senders support.

- `0x000` (low ten bits of 0x00010000): **inferred.**
  Not a block: the constant 0x10000 is only the `lui` half of every such pair, and 37 sites in 25 binaries, led by
  `glXSwapIntervalSGI` in `libGL.so`, load it as a base before adding an offset, as `__glOdyim_BlendFunc` does at 0x0d95d6f4.
- `0x001` (low ten bits of 0x00010001): **established.**
  Not a board block. `__glOdyim_BlendFunc` ORs it into the context dirty word at +26976 (0x0d95d714), and
  `__glOdyim_Viewport` and `__glOdyim_BlendEquationEXT` do the same; `libGL.so` also stores it as the GLX
  make-current-read request (`glXGetCurrentReadDrawableSGI`).
- `0x002` (low ten bits of 0x00010002): **established.**
  Not a board block: the dirty-word update that `__glOdyim_Enable`, `__glOdyim_Disable` and `__glOdyim_ShadeModel` build
  (eight sites in the first two), and the GLX create-video-source request that `glXCreateGLXVideoSourceSGIX` stores at 0x0d824c74 in `libGL.so`.
- `0x003` (low ten bits of 0x00010003): **inferred.**
  Not a board block: the scan finds no libGLcore or kernel sender, and `libGL.so` builds it in
  `glXDestroyGLXVideoSourceSGIX` as the destroy half of the video-source pair.
- `0x008` (low ten bits of 0x00010008): **inferred.**
  Not a board block: `__glOdyim_FogFuncSGIS` builds it as a dirty bit, and `glXDestroyGLXPbufferSGIX` in `libGL.so` stores
  it as the pixel-buffer destroy request.
- `0x009` (low ten bits of 0x00010009): **established.**
  The GLX change-drawable-attributes request, stored by `glXSelectEventSGIX` at 0x0d820e18 in `libGL.so` after request byte +1 is set
  to 16; no libGLcore or kernel routine builds it.
- `0x00a` (low ten bits of 0x0001000a): **established.**
  The GLX get-drawable-attributes request, stored at 0x0d821064 by `__glXGetDrawableAttributes` in `libGL.so`, a with-reply
  request (byte +1 is 17).
- `0x00b` (low ten bits of 0x0001000b): **established.**
  The GLX join-swap-group request, stored at 0x0d839934 by `glXJoinSwapGroupSGIX`; the kernel half of a swap group is
  `RRM_SwapGroup` (`kernel/ioctls.md`).
- `0x00c` (low ten bits of 0x0001000c): **established.**
  The GLX bind-swap-barrier request, stored at 0x0d839a60 by `glXBindSwapBarrierSGIX` in `libGL.so`.
- `0x00d` (low ten bits of 0x0001000d): **established.**
  The GLX query-maximum-swap-barriers request, a with-reply request stored at 0x0d839b90 by
  `glXQueryMaxSwapBarriersSGIX`.
- `0x00e` (low ten bits of 0x0001000e): **established.**
  The GLX query-hyperpipe-network request, stored at 0x0d83a548 by `glXQueryHyperpipeNetworkSGIX`; its kernel
  counterpart is `gfP_OdsyHPgetTopology` (`kernel/ioctls.md`).
- `0x00f` (low ten bits of 0x0001000f): **established.**
  The GLX query-hyperpipe-config request, stored at 0x0d83aca8 by `glXQueryHyperpipeConfigSGIX`, with the kernel counterpart
  `gfP_OdsyHPgetConfig`.
- `0x010` (low ten bits of 0x00010010): **established.**
  The GLX hyperpipe-config request stored at 0x0d83a880 by `glXHyperpipeConfigSGIX`; `__glOdyim_ClipPlane` builds the
  same low bits as a dirty-word update in libGLcore.
- `0x011` (low ten bits of 0x00010011): **established.**
  The GLX destroy-hyperpipe-config request, stored at 0x0d83aafc by `glXDestroyHyperpipeConfigSGIX` in `libGL.so`.

## Block ids of the command words above

Each entry starts with the block id, the ten-bit register number inside a class-1 word, and names the word or words
that carry it. The shadow offsets are the replay table of `odsyRestoreRaster` (`odsy_ctxsw.o`, `buzz/README.md`).

- `0x004` (raster-mode block, sent by the textport): **established.**
  One operand. The X textport sends it for raster mode (`buzz/README.md`, command-stream table), and `odsyRestoreRaster`
  (`odsy_ctxsw.o`) replays that operand from hardware-shadow offset 0x84.
- `0x005` (one-operand block): **established.**
  `odsyRestoreRaster` (`odsy_ctxsw.o`) reads its one operand from hardware-shadow offset 0x88 and sends it in send order;
  the command-stream table in `buzz/README.md` gives the operand count and the offset.
- `0x006` (one-operand block, shadow offset 0x468): **established.**
  The replay of the raster state in `odsyRestoreRaster` (`odsy_ctxsw.o`) sends one operand taken from hardware-shadow offset 0x468.
- `0x013` (texture LOD block, `BUZZ_REG_TEXLOD` in `BUZZ.h`): **established.**
  Four operands, replayed from hardware-shadow offset 0x1bac by `odsyRestoreRaster` (`odsy_ctxsw.o`) with the texture
  level-of-detail state.
- `0x015` (one-operand block, shadow offset 0x8c): **established.**
  One operand, replayed from hardware-shadow offset 0x8c by `odsyRestoreRaster` (`odsy_ctxsw.o`) in its send order.
- `0x016` (texture mode block): **established.**
  Seven operands TEXMODE0 to TEXMODE6 sent as word 0x00011c16 when the texture dirty bit 0x200 is set;
  the kernel replays the same seven words from hardware-shadow offset 0x14c.
- `0x017` (window descriptor block): **established.**
  Four operands copied from context +0x969c to +0x96a8 by `__glOdysseyValidateHardware` as word 0x00011017 (the X module
  copies them from +6948 to +6960 of its own context); the kernel's
  `odsyRestartContext` sends it too and replays it from hardware-shadow offset 0x1b24.
- `0x018` (block with no operand, `odsy_ctxsw.o`): **unknown: no shipped software or published source depends on it.**
  The block has no operand and no shadow offset in the replay table of `odsyRestoreRaster`. Word 0x00010018 is built in `odsyRestoreRaster`, `odsy_mm_obj_xfr_bs` and libGLcore's `__glOdysseyValidateHardware`, and `odsy_mm_obj_xfr_bs` sends it after its `odsyDMAWait` call, between two settle groups (`kernel/driver-functions.md`); `odsyDMAWait` itself sends no command word. The drivers never read a result from it, so no shipped software or published source depends on its effect. Routes tried: the binary scan, the decompiled libGLcore listing (the Odyssey GL driver context source unit is the only file with the word), `BUZZ.h`.
- `0x019` (settle-sequence word, `libGLcore.so`): **unknown: no shipped software or published source depends on it.**
  Block 0x019 has no operand. It is the middle word of the settle sequence, between the 250 and 150 waits, and the senders place it there: the ten libGLcore routines, the kernel members and the forty X-module routines listed under word 0x00010019. The placement is the drivers' choice, and they never read a result after it, so no shipped software or published source depends on what the board does with it. Routes tried: the decompiled libGLcore listing (the Odyssey GL driver pixmap object source unit, the Odyssey GL driver context source unit and the Odyssey GL driver native context source unit carry the word), the binary scan, `BUZZ.h` section 5, and `buzz/README.md`.
- `0x01a` (six-operand block, shadow offset 0x90): **established.**
  Six operands, read from hardware-shadow offset 0x90 when `odsyRestoreRaster` (`odsy_ctxsw.o`) replays the block.
- `0x01b` (texture environment block): **established.**
  Five operands as word 0x0001141b when dirty bit 0x100 is set; the first operand's bits 2:0 are the environment
  mode from `__glOdysseyTextureSetOp`. Replayed from hardware-shadow offset 0x138.
- `0x01c` (three-operand block, shadow offset 0x1a04): **established.**
  Three operands, sent by `odsyRestoreRaster` (`odsy_ctxsw.o`) from hardware-shadow offset 0x1a04 on a context restore.
- `0x01d` (two-operand block, shadow offset 0xa8): **established.**
  Two operands at hardware-shadow offset 0xa8, which `odsyRestoreRaster` (`odsy_ctxsw.o`) replays in order.
- `0x01e` (one-operand block, shadow offset 0xb0): **established.**
  One operand at hardware-shadow offset 0xb0, replayed by `odsyRestoreRaster` (`odsy_ctxsw.o`) beside 0x01f at 0xb4 and 0x020 at 0xb8.
- `0x01f` (state block between alpha test and depth test): **established.**
  Word 0x0001041f with one operand, replayed from hardware-shadow offset 0xb4 beside 0x01e at 0xb0 and
  0x020 at 0xb8; libGLcore's `__glOdysseyClear` sends it twice. The operand is the stencil function, reference, mask and operations (**inferred**, [raster-reference.md](raster-reference.md#stencil)).
- `0x021` (blender block: equation, factors, constant colour): **established.**
  Word 0x00010c21 with three operands, a control word (equation and blend factor codes) and a packed RG and BA colour, from the text-port state set-up routine and
  `__glOdysseyValidateHardware`; the kernel replays it from hardware-shadow offset 0xbc.
- `0x020` (one-operand block, shadow offset 0xb8): **established.**
  One operand at hardware-shadow offset 0xb8, replayed by `odsyRestoreRaster` (`odsy_ctxsw.o`) next to the 0x01e and 0x01f blocks.
- `0x022` (one-operand block, shadow offset 0xc8): **established.**
  One operand at hardware-shadow offset 0xc8; `odsyRestoreRaster` (`odsy_ctxsw.o`) replays it on a context restore.
- `0x023` (texture-clip block): **inferred.**
  Word 0x00011023, four operands, replayed from hardware-shadow offset 0xe8 and sent by the text-port state set-up routine twice; `opengl/opengl.md`
  records that the X module and textport send it with the 0x022 sequencer pair, which is why it reads as part of
  the colour-handling state.
- `0x028` (first of four 16-operand blocks): **established.**
  Word 0x00013c28 goes out from `__glOdysseyValidateHardware` as the first sixteen words of the shadow region at
  context 0x1070; the kernel replays it from hardware-shadow offset 0x1070. What the words hold is unknown.
- `0x029` (second 16-operand block, `libGLcore.so`): **established.**
  Word 0x00013c29, the next sixteen shadow words after 0x028, replayed twice by `odsyRestoreRaster`; contents unknown.
- `0x02a` (third 16-operand block, `libGLcore.so`): **established.**
  Word 0x00013c2a, sent between 0x029 and 0x02b by `__glOdysseyValidateHardware`; contents unknown.
- `0x02b` (fourth 16-operand block, `libGLcore.so`): **established.**
  Word 0x00013c2b closes the four-block layout of the 64-word region in `__glOdysseyValidateHardware`; contents unknown.
- `0x030` (first post-filter block): **established.**
  Word 0x00012030, eight operands in mode 1 of the post-filter mode word at context 0x8ce8, taken from the image
  state; replayed from hardware-shadow offset 0x1174 by `odsyRestoreRaster`.
- `0x031` (second post-filter block, `libGLcore.so`): **established.**
  Word 0x00012031, the next eight words in mode 1. A copy command shares the id 0x031 in the class-0 space
  (`opengl/opengl.md`, `odsyCopyRectBody`), so the two id spaces are separate.
- `0x032` (third post-filter block, `libGLcore.so`): **established.**
  Word 0x00012032, eight operands in mode 1 from `__glOdysseyValidateHardware`; the third of the four colour-channel sets.
- `0x033` (fourth post-filter block): **established.**
  Word 0x00012033, eight operands, the last of the mode-1 sets; the layout of its words is signed 3.12 scale and bias
  pairs (`BUZZ.h`, post-filter block).
- `0x038` (one-block layout of the 64-word region, `odsy_ctxsw.o`): **established.**
  Word 0x00013c38, sixteen operands, chosen when the mode word at shadow 0x106c is 2; sent by `odsyRestoreRaster`
  and `__glOdysseyValidateHardware`. Contents unknown.
- `0x03a` (four-word layout of the 64-word region, `odsy_ctxsw.o`): **established.**
  Word 0x0001103a, four operands, chosen when the mode word at shadow 0x106c is 3, from `odsyRestoreRaster`;
  contents unknown.
- `0x03b` (mode-2 post-filter block, `libGLcore.so`): **established.**
  Word 0x0001203b, eight operands from context 0x8cec; `__glOdysseyTextureActivate` fills them from the texture object's
  post-filter scale and bias, so texture post-filtering uses this block.
- `0x03d` (mode-3 post-filter block, `odsy_ctxsw.o`): **established.**
  Word 0x0001083d, two operands, a scale of 0x1000 and a bias of 0 that the context's default-state routine
  writes; the kernel replays it in `odsyRestoreRaster`.
- `0x03e` (texture offset block, `libGLcore.so`): **inferred.**
  Three words, the texture offset values. `__glOdysseyValidateHardware` (`software/opengl/decomp/ODYSSEY/ody_context.c`) sends them as word 0x00010c3e with operands from the context at +0x8d6c, +0x8d70 and +0x8d74. `__glOdysseyValidateTextureState` (the texture module) copies those three from the texture state's +0xd0, +0xd4 and +0xd8 words, and `SetTexOffsetValues` (the texture module) zeroes the same three words, so the block sends the texture's offset set. Replayed from hardware-shadow offset 0x11f4 by `odsyRestoreRaster`.
- `0x03f` (glyph set-up block, one operand at 0x80): **established.**
  The textport's glyph set-up sends the block (`buzz/README.md`, command-stream table), and `odsyRestoreRaster`
  (`odsy_ctxsw.o`) replays its operand from hardware-shadow offset 0x80.
- `0x040` (clip-origin block): **established.**
  Word 0x00010840 with a doubleword built from the board record and a drawable word, stored twice by `odsyClipPush`
  (`odsy_clip.o`) and by `__glOdysseySetDrawbuf` in libGLcore; the kernel's clip push writes it before block 0x041.
- `0x041` (drawable origin block): **established.**
  Word 0x00010841 with two operands whose low 13 bits `gf_OdsyValidateClip` fills from the drawable's x and y at
  offsets 104 and 108; replayed from hardware-shadow offset 0x2b60.
- `0x042` (image-chain state block): **established.**
  Word 0x00010842, two operands, built by `__glOdysseyImageChainAddOpAcceptSignedDataFromHost` and replayed from
  hardware-shadow offset 0x1ca4. Field layout unknown.
- `0x044` (block around save and DMA, `odsy_ctxsw.o`): **unknown: no shipped software or published source depends on it.**
  Block 0x044 with operand 0. Word 0x00010444 is stored once by `gf_OdsyPcxSwap`, twice by `odsyDMAOps`, including on the DMA error drain (`kernel/kernel.md`), and twice by `odsyRestartContext`, and libGLcore's `__glOdysseyVertexWARClip` sends it too. The drivers never read a result from it, so no shipped software or published source depends on its effect. Routes tried: the binary scan, a literal search of the decompiled libGLcore listing (no store of the word), `BUZZ.h`, `kernel/kernel.md`.
- `0x045` (gamma-fit block, `odyssey.so`): **unknown: no shipped software or published source depends on it.**
  Block 0x045 with two operands, sent only by the X module: `odsyGammaFit` (`+0x16f6884` to `+0x16f6938`, whole tail read) stores the words 0x00010845, then 292.0 divided by the fitted exponent converted to an integer by truncation, then 0x76ff, through the board-private record's port pointer reloaded before each store; the middle value is limited to 255 by an unsigned comparison, so a negative result also gives 255 (that the first operand is a display gain tied to the exponent is **inferred** from the routine that builds the default ramp, which stores the same two values), and `odsyInitDefaultHW` sends two screen set-up words. The drivers never read a result back from the board for it, so no shipped software or published source depends on what the two operands set. Routes tried: a text search of the X module and kernel listings under `software/xsgi/` and `software/kernel/ip30/` for the word and the constant, the binary scan, `BUZZ.h`, and [`tokens.md`](tokens.md).
- `0x046` (pad block, `odsy_init.o`): **inferred.**
  Word 0x00010046, no operand, repeated after each wait of the settle sequence and stored by `odsyInitCfifo` before the
  2000 microsecond delay of microcode load; read as a no-op filler from the repeats.
- `0x047` (zero state block): **established.**
  Word 0x00011847 with six operands, always zero because `__glOdysseyInitDefaultValues` zeroes the source words and
  nothing else writes them; replayed from hardware-shadow offset 0x1b94. Effect unknown.
- `0x04c` (state block replayed from 0x1cac, `libGLcore.so`): **established.**
  Word 0x0001044c, one operand, sent by `__glOdysseyValidateContext` and replayed by `odsyRestoreRaster`. Field unknown.
- `0x048` (three-operand block, shadow offset 0xcc): **established.**
  Three operands taken from hardware-shadow offset 0xcc when `odsyRestoreRaster` (`odsy_ctxsw.o`) rebuilds the state after a switch.
- `0x04d` (third stipple-sized bitmap): **established.**
  Word 0x00013c4d, sixteen operands, replayed from hardware-shadow offset 0xf8 beside the stipple halves 0x04e at 0x00 and
  0x04f at 0x40. Contents unknown.
- `0x04e` (first half of the 32 x 32 stipple or glyph bitmap): **established.**
  Sixteen operands from hardware-shadow offset 0x00, the first of the two halves that `odsyRestoreRaster` (`odsy_ctxsw.o`)
  replays for the bitmap (`BUZZ.h` section 5).
- `0x04f` (second half of the 32 x 32 stipple or glyph bitmap): **established.**
  Sixteen operands from hardware-shadow offset 0x40, the half that `odsyRestoreRaster` (`odsy_ctxsw.o`) replays beside 0x04e at 0x00.
- `0x050` (context select block): **established.**
  Word 0x00010850, two operands: `gf_OdsyPcxSwap` and `odsyRestartContext` send ((slot << 12) AND 0x7f000) OR x OR 0xf and 0
  to switch the board's context (`BUZZ.h`, context save).
- `0x051` (one-operand block, shadow offset 0x1b20): **established.**
  One operand taken from hardware-shadow offset 0x1b20 by `odsyRestoreRaster` (`odsy_ctxsw.o`) when it replays the raster state.
- `0x052` (one-operand block, shadow offset 0xe4): **established.**
  The replay table of `odsyRestoreRaster` (`odsy_ctxsw.o`) gives it one operand, read from hardware-shadow offset 0xe4 when the block is sent.
- `0x053` (rectangle-copy block): **established.**
  Word 0x00011453, five operands from context +6964 to +6980, sent by `odsyCopyRectBody` after block 0x258;
  replayed from hardware-shadow offset 0x1b34.
- `0x054` (command FIFO set-up block, `odsy_init.o`): **established** word and sender; role **established** from the IRIX 6.5.7 standalone driver, **unknown** from the 6.5.30 binaries.
  Word 0x00010854 with operands 0 and 0x0fffffff, built by `odsyInitCfifo` before the microcode download. The two operands are the bottom and top byte addresses of the range of board memory that writes other than the command FIFO may reach ([software-expectations.md](software-expectations.md), block 0x054; `BUZZ.h` section 5). The 6.5.30 code sends 0 and 0x0fffffff, read from `odsyInitCfifo`.
- `0x056` (state block replayed from 0x1cb0, `libGLcore.so`): **established.**
  Word 0x00010456, one operand, built by `__glOdyim_PolygonOffsetEXT`, `__glOdysseyFindWindowSize` and
  `__glOdysseyValidateContext`. Bits 11:0 take the window height (**inferred**, [registers.md](registers.md); [libglcore-odyssey-reads.md](../../software/opengl/libglcore-odyssey-reads.md), the window-moved routine); the other bits are unknown.
- `0x057` (state block replayed from 0x1cb4, `libGLcore.so`): **established.**
  Word 0x00010457, one operand, sent only at context set-up, always 13 (0xd). Field layout unknown.
- `0x058` (one-operand block, shadow offset 0xd8): **established.**
  One operand at hardware-shadow offset 0xd8, which `odsyRestoreRaster` (`odsy_ctxsw.o`) replays in the row of blocks
  that also holds 0x01e, 0x01f and 0x020.
- `0x250` (six-operand context block, `libGLcore.so`): **unknown: no shipped software or published source depends on it.**
  Word 0x00011a50 carries six operands, the context words at +0x10000 - 26796 to +0x10000 - 26776, and `__glOdysseyInitDefaultValues` sends it after block 0x007 (`software/opengl/decomp/ODYSSEY/ody_context.c`); `__glOdysseyValidateFragment` sends it the same way. It is the first of eight same-shaped blocks, 0x250 to 0x257, that `odsyRestoreRaster` replays after block 0x007 with indexes 0 to 7, each with six operands from the shadow at +7132 plus 24 bytes per index. The drivers never read a result from these six words, so no shipped software or published source depends on what they set. Routes tried: the binary scan, the decompiled listings for the word (the Odyssey GL driver fragment source unit and the Odyssey GL driver context source unit), `BUZZ.h`, and `buzz/README.md`.
- `0x258` (copy-prefix block, `odsy_dma.o`): **unknown: no shipped software or published source depends on it.**
  Word 0x00010658 with operand 0x00120000, sent by `odsyCopyRectBody` before the rectangle-copy block 0x053 and by the other senders listed under word 0x00010658 (five more X-module routines, five libGLcore routines, and the kernel's `odsyDMAOps`, `odsyDMAOp` and `odsyRestartContext`); `odsyRestoreRaster` sends the word with operand 0x00110000. The drivers never read a result from it, so no shipped software or published source depends on what the operand selects. Routes tried: the binary scan, the decompiled listing for the word (the Odyssey GL driver pixmap object source unit), `BUZZ.h`, `kernel/kernel.md`.
- `0x25a` (tag write-back block, `libGLcore.so`): **inferred.**
  Word 0x00010a5a, two operands, a slot number ORed with 0x8000 and a 16-bit tag, sent by `__glOdyGetFromHardware`
  and the kernel's `odsyDMAOp`; the reading is that the board writes the tag to that location, which libGLcore polls.
- `0x2bc` (level descriptor 60, `libGLcore.so`): **established.**
  Word 0x00010ebc is block 0x280 + 60 with three operands, which `DownsampleTextureThruHW` fills and sends to render into
  a texture level; word 0 is the level's board address and word 1 its pitch in tiles (inferred, `buzz/README.md`).
- `0x007` (block, `libGLcore.so`): **unknown: no shipped software or published source depends on it.**
  Word 0x00010407 carries it with one operand, an index from 0 to 7. `odsyRestoreRaster` (`odsy_ctxsw.o`) loops eight times with the index counting down from 7: it sends the word with the index, then the six-operand word for block 0x250 plus the index (0x257 down to 0x250), whose operands it loads from the context's hardware shadow at +7132 plus 24 bytes per index. `__glOdysseyInitDefaultValues` and `__glOdysseyValidateFragment` send the word with operand 0 just before block 0x250, and `ValidateFragmentLightColor` sends it with a register index before a word it forms as 0x11800 or the index plus 592 (0x250). The drivers never read a result back from it, so no shipped software or published source depends on what it sets. Routes tried: the binary scan for word 0x00010407, the decompiled senders in the Odyssey GL driver fragment source unit, the Odyssey GL driver lighting source unit and the Odyssey GL driver context source unit, `BUZZ.h`, and the replay table in `buzz/README.md`.
- `0x024` (block, `odsy_tport.o`): **established** word and senders, **inferred** role.
  Word 0x00010424, one operand: the text-port state set-up routine writes and reads hardware-shadow offset 0x2b68, and `odsyRestoreRaster` replays
  that offset; `odsyPushBufferSelect` instead builds a 4-bit buffer mask from the board record's flags at +568
  (12 or 0 when the related record's +32 word has a bit of 0x3c00 set) and sends it after a settle sequence. The operand
  reads as the draw-buffer select (by inference).

## Attribute-form words that carry other state

- `0xcf80a92f` (slot 15, ten operands, opcode 0x12f, `odsy_ctxsw.o`): **established.**
  A ten-operand state word: `odsyCopyRectBody` sends four floats from context +6988 to +7000, then the source rectangle
  corners as floats and two zeros, ahead of a Vertex2 word, when the copy needs the transform engine; `odsyRestartContext` and `odsyDMAOps` send the same word in the kernel. What the ten floats set on the board is unknown.
- `0xcf809014` (slot 15, four operands, opcode 0x14, `odsy_init.o`): **established.**
  Built only by `odsyZeroOut`, which sends it once, after the zero fill, followed by four zero operands. The fill itself is the word `0x0740`
  (class-0 id `0x340`, the constant 1856) with operand 448, then 36 groups of the word `0x00003f41` (class-0 id `0x341`, count 15 meaning 16) each followed by 16 zero
  words (576 zeros), sent through the command FIFO port. **established** for the sequence (IP30 `odsy_init.o` disassembly). So `0x3f41` frames 16 data words for the port that `0x340` addressed;
  that the port steps its address on each word is **inferred** from the single address store, and which memory it clears, and what register `0xcf809014` addresses, are unknown.

- `0x8f80a944` (ten-operand state word, opcode 0x144, `libGLcore.so`): **inferred.**
  The clear-rectangle form. `__glOdysseyClear` (`software/opengl/decomp/ODYSSEY/ody_clear.c`) sends it after the primitive begin word 0x14400 with operand 7 and before the end word 0x14001, with ten operands: four floats loaded from words 0, 4, 8 and 12 of the record that the pointer at 196(sp) names, the first corner as two floats converted from the integers at 208(sp) and 212(sp), the float at 200(sp), the second corner as two floats (those integers plus the ones at 216(sp) and 220(sp)), and the float at 200(sp) again. The branch at 0xd96794c, taken when a3 is nonzero, skips these stores. `LoadAndSendStippledQuads` (the bitmap module) sends the same word.
- Saved colour record reader (`libGLcore.so`): the library's reader of a saved colour record has a separate handler for each of the fourteen colour word types 8 to 21 (read as code, established; the board's integer conversion for those types is **unknown**).
- `0x8f80b968` (fourteen-operand state word, opcode 0x168, `libGLcore.so`): **inferred.**
  The textured-rectangle form. `DownsampleTextureThruHW` (`software/opengl/decomp/ODYSSEY/ody_texture.c`) sends it between the begin word 0x14400 with operand 7 and the end word 0x14001, with fourteen operands: four zero words, the first corner as two floats, a zero word, the second corner as two floats, then a zero word and four more operands that the routine computes. the image-move module and the bitmap module send the same word.
- `0x908091bb` (four-operand state word, opcode 0x1bb, `libGLcore.so`): **inferred.**
  A table write: four floats stored at the entry that the preceding register-0x31 word selects. `__glOdysseyInitLighting` (`software/opengl/decomp/ODYSSEY/ody_lighting.c`) sends it after the index words for entries 240 and 244 with four zero floats. `__glOdysseyValidateClipPlanes` (the context module) sends it once per enabled user clip plane, after register-0x31 index 288 plus four times the count of planes already sent, with the plane's four floats, copied from the array that the context word at +0x6d4 points to (16 bytes per plane) into the context's shadow words first. the texture-generation module sends it for texture-generation planes, and [`ucode/buzz_isa.md`](../../software/ucode/buzz_isa.md)'s register table places the 0x1bb stores at the register-0x31 parameter base.

## Constant words and operands the kernel builds that match no word family

The inventory's second store scan lists every constant the kernel and library store through the FIFO port, not only words of a known family. These twelve kernel entries are from 6.5.30 disassembly of `odyssey.a`; the address after each name is the instruction that completes the constant.

- `0x0007f00f` (operand of block 0x050, `odsy_ctxsw.o`): **established.**
  `gf_OdsyPcxSwap` completes it with `ori a3,a3,0xf00f` at 0x7c4 and again into `s6` at 0x81c, and stores it directly after `0x00010850` with a zero operand following.
  It is the context-select operand for slot 127, the value used when no context is incoming: 127 shifted to bits 18:12, ORed with 0xf (`kernel/driver-functions.md`, the context switch).
- `0x00ffffff` (second operand of the reset form of block 0x04b, `odsy_clip.o`): **unknown: no shipped software or published source depends on it.**
  `odsyClipPush` builds it with `lui 0xff` and `ori 0xffff` at 0xa78 and stores it between a zero operand (0xa70) and six more zeros (0xa84, 0xa8c, 0xa94, 0xa9c, 0xaa4 and 0xab0), so the eight operands read 0, 0xffffff and six zeros. The host writes it into the FIFO and no shipped software reads it back, so no shipped software or published source depends on what the block sets. Routes tried: the binary scan, a text search of the kernel disassembly for the constant (none, since it is built with `lui` and `ori`), `BUZZ.h`, `buzz/README.md`.
- `0x0fffffff` (second operand of block 0x054, `odsy_init.o`): **established** value and site, **inferred** reading.
  `odsyInitCfifo` builds it with `lui 0xfff` and `ori 0xffff` at 0x23c0 and stores it at 0x23c4 straight after a zero operand, behind the word `0x00010854`.
  Inferred from the pair (0, 0x0fffffff) that these are the bottom and top byte addresses of the memory range unprivileged writes may reach (`buzz/README.md`, block 0x054); the code shows the values and their order only.
- `0x8e809015` (data-load word, `odsy_ctxsw.o`): **established.**
  `odsyRestoreXform` loads its high half with `lui 0x8e80` at 0x2790 and pushes it with four floats after the lighting data address in register 0x32, once for entry 24 and then for entries 0 to 23.
  The bit-23 and count-field decoding makes it a four-operand word; the data memory it fills is described in `buzz/README.md` section 4.
- `0x9080bda2` (16-operand block word, `odsy_ctxsw.o`): **established.**
  `odsyRestoreXform` completes it with `ori t9,t9,0xbda2` at 0x27e8 and stores it at 0x2810 inside the register 0x31 replay loop, ahead of each run of sixteen words.
  The word's field layout is unknown; [`words.md`](words.md) above ties it to the 512-word table behind register 0x31.
  The X server's default-state set-up (`odsyInitDefaultHW`, `odyssey.so` 0x15c68d0 inside it) also sends it, after setting register `0x31`, followed by 16 floats computed from the screen size; the OpenBSD console set-up sends it with 16 constants. **established** (carried from the Origami datasheet reading; `odyssey.so` not re-read here). That the table behind register `0x31` is the transform engine's matrix and constant store is **inferred** (OpenBSD labels its upload the transform set-up).
- `0x9080bdc8` (16-operand block word, `odsy_ctxsw.o`): **established.**
  Built in `odsyRestoreXform` by `lui t2,0x9080` at 0x2af8 and `ori` at 0x2b04, and sent once register 0x34 is set to index 0, followed by sixteen words from the saved hardware state.
  Register 0x34 is a 68-word table; this block is its first sixteen words (`buzz/README.md` section 4).
- `0x908091df` (four-operand block word, `odsy_ctxsw.o`): **established.**
  `odsyRestoreXform` completes it with `ori` at 0x2c00 after `lui a2,0x9080` at 0x2bf4 and sends it at register 0x34 index 16 with four words from the saved state.
  These are table words 16 to 19 of the 68-word table of register 0x34.
- `0x908091ea` (four-operand block word, `odsy_ctxsw.o`): **established.**
  `odsyRestoreVB` builds it at 0x39b8 and 0x39c0 and stores it at 0x39c4, then two saved words each followed by a copy with bit 31 flipped (`xor` with 0x80000000 at 0x39d4 and 0x39e8).
  That is the front and back (t, -t) pairs the library sends as shininess operands ([`ucode/buzz_isa.md`](../../software/ucode/buzz_isa.md), routine 490).
- `0x90808800` (program-switch word, `odsy_ctxsw.o`): **established.**
  `odsySetProgram` builds it with `lui at,0x9080` at 0x4a68 and `ori` at 0x4a74, stores it at 0x4a7c and follows it with two zero operands, the two its count field (bits 13:10) names.
  The library's program switch sends the same word before it loads registers 0x33, 0x29, 0x2a and 0x2c ([`ucode/buzz_routines.md`](../../software/ucode/buzz_routines.md)); the other fields are unknown.
- `0x90008116` (state word, `odsy_clip.o`): **established.**
  `odsyClipPush` sets the high half with `lui t9,0x9000` at 0x72c, completes it with `ori t9,t9,0x8116` at 0x824, and sends it when bit 27 of hardware-state word 6956 is clear (`opengl/opengl.md`, the clip push).
  The other branch sends blocks 0x041, 0x04b and 0x040 instead. Field layout unknown.
- `0x9000bda2` (state word, `odsy_clip.o`): **established.**
  `odsyClipPush` completes it with `ori a0,a0,0xbda2` at 0x800 and stores it at 0x808, directly after `0x31008140` and before `0x00010841`.
  It is the clip push's only block word of this form; its fields are unknown.
- `0x8f80a92f` (ten-operand state word, `odsy_clip.o`): **inferred.**
  `gfP_OdsyClearBuffer` builds it at 0xe2c; its count field (bits 13:10) is ten, the same as the pixel-copy word `0xcf80a92f` in `opengl/opengl.md`.
  The clear sends it with primitive type 0xa ([`raster.md`](raster.md)); what the ten operands are in this form was not traced.

## Words re-read against the shipped code

Each entry below was read from the disassembly of the build it names. The senders are the first ones found; the same word appears at more sites in the same binaries.

- `0x2e008380` (sequencer register 0x2e, value 896, `odsy_init.o`): **established.**
  `odsyInitCfifo` stores it at 0x2464 as the first of three header words before the microcode download, then `0x2600807f` at 0x2470 and the record-address word `0x27008000` at 0x2478. They go out once, ahead of the loop at 0x2494 that sends 2048 records of six halfwords each.
- `0x2600807f` (sequencer register 0x26, value 127, `odsy_init.o`): **established.**
  Stored by `odsyInitCfifo` at 0x2470, directly after `0x2e008380` and before `0x27008000`; the data 127 is the low ten bits and no higher part is set.
- `0x00010854` (block 0x054, two operands, `odsy_init.o`): **established.**
  `odsyInitCfifo` stores it at 0x23ac, followed by the operands 0 at 0x23b8 and 0x0fffffff at 0x23c4, then five doublewords, the word `0x00010046` and a call to `odsy_usdelay` at 0x2414, before it reads +0x201594 of the board to check for 0x003d0046.
- `0x298080c5` (sequencer register 0x29, value 1221, `libGLcore.so`): **established.**
  In the 64-bit media build `__glOdysseySetProgram` stores it at 0x220e4c0, in the return's delay slot, when the byte at +0x285e0 of the context is set, so a program select costs one word when the flag is on. `__glOdysseyValidateProgram` also stores it; the patch libraries use `0x29808062` for the same job.
- `0x22008000` (sequencer register 0x22, value 0, the textport routine in `odsy_tport.o`): **established.**
  The word is built from the cached value at shadow +9828 (cleared at 0x274), so it is the RGB form of the register pair; the matching `0x23008002` is built from +9832 (set to 2 at 0x27c) and stored at 0x2e4. The index form instead puts 1 and 3 into those two shadow words at 0x7e0 and 0x7e8.
- `0x8f80a944` (ten-operand state word, `libGLcore.so`): **established.**
  `__glOdysseyClear` in the o32 media build stores it at 0xd967970 right after the headers `0x00014400` and the operand 7. Ten words follow: the four colour floats, the corner coordinates (x, y, depth, x plus width, y plus height, depth) converted with `cvt.s.w`, and the closing header `0x00014001` at 0xd967a10.
- `0x8f80b968` (fourteen-operand state word, `libGLcore.so`): **established.**
  Stored after `0x00014400` and the operand 7 by `LoadAndSendStippledQuads` at 0x21a3c84 in the 64-bit media build and by `DownsampleTextureThruHW` at 0xd9d17e8 in the n32 build; fourteen words (the quad's corner coordinates and texture values) follow and `0x00014001` closes the packet at 0xd9d1880.
- `0xc580c406` (colour slot 5, one operand, opcode 6, `libGLcore.so`): **established.**
  The integer colour-index header. `__glOdyim_Indexi` in the o32 media build sends it with the integer from a0 in one doubleword store at 0xdadf498, and the kernel's colour routine `odsy_color` forms it at 0xa54 in `odsy_tport.o`.
- `0xc580cc08` (colour slot 5, three operands, opcode 8, `libGLcore.so`): **established.**
  Header of an unsigned-byte RGB colour. `__glOdyim_Color3ub` forms it at 0xdade70c and sends it with three byte operands, and the textport routine in `odsy_tport.o` forms it at 0x2e8 and stores it followed by the three bytes of its colour argument, each masked with 0xff.
- `0xce80cc08` (scratch slot 0xe, three operands, opcode 8, `libGLcore.so`): **established.**
  The scratch-slot twin of the unsigned-byte colour header: `__glOdyim_ScratchColor3ub` forms it at 0xdade74c, and `odsy_color` in `odsy_tport.o` forms it at 0xa28.
- `0x00010422` (block 0x022, one operand, `odsy_tport.o`): **established.**
  The textport routine stores it at 0x434, followed by the third argument a2, which it also saves into the shadow word at +200; `odsyRestoreRaster` replays it from that shadow offset at 0xd4c.
- `0x00010424` (block 0x024, one operand, `odsy_tport.o`): **established.**
  Stored at 0xec by the textport routine with the shadow word at +11112 as its operand; that word was set at 0x54 to 12, or to a5 when the fourth argument equals 2. `odsyRestoreRaster` sends it again at 0x1f34.
- `0x00010404` (block 0x004, one operand, `odsy_tport.o`): **established.**
  The raster-mode word of the textport routine, stored at 0x254 and again at 0x7c0 with the shadow word at +132 as operand; before the first store the routine ORs the bits 0x10 and 0x8 into it (0x170 and 0x174) and before the second it ORs 0x80000.
- `0x00010c21` (block 0x021, three operands, `odsy_tport.o`): **established.**
  The blender words. The textport routine stores the header at 0x200 and sends the shadow words at +188, +192 and +196, which it sets to 512 and two colour-derived values at 0x1d0 to 0x1fc; the second path at 0x76c sets +188 to 512 and +196 to 1 instead.
- `0x00011017` (block 0x017, four operands, `odsy_tport.o`): **established.**
  Stored at 0x4e8 by the textport routine and followed by the four shadow words at +6948 to +6960, which the routine loads one by one; `odsyRestoreRaster` and `odsyRestartContext` send the same header at 0xb5c and 0x4d54.
- `0x00011023` (block 0x023, four operands, `odsy_tport.o`): **established.**
  The textport routine stores it at 0x344 and at 0x89c with the four shadow words at +232 to +244; the first two are built from the colour argument a3 at 0x320 to 0x340, and `odsyRestoreRaster` sends the same block at 0xbec.
- `0x0001043f` (block 0x03f, one operand, `libGLcore.so`): **established.**
  `LoadAndSendStippledQuads` stores it at 0x21a3b18 in the 64-bit media build, followed by one context word, and then the two 16-word bitmap blocks `0x00013c4e` and `0x00013c4f`; the kernel's `odsy_drawbitmap` forms it at 0x1088 in `odsy_tport.o`, where the block serves glyph set-up.
- `0x00010407` (block 0x007, one operand, `odsyRestoreRaster`): **established.**
  `odsyRestoreRaster` stores it at 0x1d74 once for each of eight indexes (7 down to 0), each time followed by block 0x250 plus the index with six operands; `__glOdysseyValidateContext` sends it once at 0xd96cfa0 with a zero operand.

### Blocks

- `0x021` (block, three operands, blender state): **established.**
  Word 0 holds the blend equation in bits 15:13 and the factor codes in bits 12:6 and 5:0; words 1 and 2 are the constant colour. The kernel's textport routine builds the header `0x00010c21` at 0x200 and `odsyRestoreRaster` at 0x10a0, both followed by the shadow words at +188, +192 and +196, and the 64-bit libGLcore forms it in `__glOdysseyValidateHardware` at 0xd96b0c8.
- `0x023` (block, four operands, shadow +0xe8): **established.**
  The textport routine sends it at 0x344 right after the sequencer pair that selects the colour form, with four words that it repacks from its second colour argument into 12-bit fields; `odsyRestoreRaster` replays it from the same shadow offset at 0xbec.
- `0x024` (block, one operand, shadow +0x2b68): **established.**
  The textport routine sets the operand to 12, or to its fifth argument when the fourth equals 2, at 0x54 and sends the word at 0xec; `odsyRestoreRaster` sends it again at 0x1f34.
- `0x03e` (block, three operands, shadow +0x11f4): **established.**
  The texture offset block. `__glOdysseyValidateHardware` forms the header `0x00010c3e` at 0xd96b440 when dirty bit 0x8000 is set and sends three operands that are zero in practice, since `SetTexOffsetValues` zeroes their source for any border value; the kernel replays the block at 0x176c.
- `0x054` (block, two operands): **inferred.**
  Sent once by `odsyInitCfifo` at 0x23ac with the operands 0 and 0x0fffffff before the microcode download. Taken as a lower and an upper bound, the pair spans the whole 28-bit range, so the block is read as opening a board-memory window to its full width.
