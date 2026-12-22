# Raster rules

Also searched as: VPro, Odyssey, `odsy`, BUZZ, V10 and V12 rasteriser, vertex snap, subpixel grid, `checkr3d`, `odydiags` frames, depth from `glRasterPos`.

The per-stage summary of what is known about the board's own arithmetic, with grades and the way to settle each unknown, is [raster-reference.md](raster-reference.md).


How BUZZ turns transformed vertices into pixels. No held document gives these rules. The VPro field diagnostics carry an expected value for them: each drawing test in `odydiags` (Internal Support Tools 2.7, 6.5.15 build) replays a command stream recorded from the board's C simulator, and `usr/diags/ody/checksum/<test>.SUM` (1280 x 1024) and `<test>.sml` (128 x 64) are the frames that simulator drew, with their CRC-32 in `csumlist` and `csumlist.sml` ([`ucode/buzz_isa.md`](../../software/ucode/buzz_isa.md), "The points test of the field diagnostics as an expected value"). A rule set that rebuilds a stored frame from its stream, with the CRC-32 matching, reproduces the vendor's simulation of the board for that stream's state.

Labels. **established** means a rule set containing the rule rebuilds the named frame with its CRC matching, and changing that rule alone makes the frame differ (the count of differing pixels is given). It is established for the state the test draws under, which each entry names. **Not tested** means every alternative tried gives the same frame, so the frames do not choose. **inferred** means partial agreement or reasoning; the pixel-difference count is given. The stored frames are the simulator's output, not a board's; that the simulator matches the board is the premise the diagnostics were built on (`ogltests.htm`), not something these frames show.

Script: `retools/tools/odsy/odydiags_frame_check.py --test points|lines|triangle|alpha|checkr3d [--small --program 214,224,234]` rebuilds one frame; `--survey` rebuilds the nine matching frames once for each rule variant and prints the differing-pixel counts (`software/ucode/runs/odydiags-raster-survey.txt`). Match logs: `software/ucode/runs/odydiags-{points,lines,triangle,alpha}-{1280x1024,128x64}.txt` and `software/ucode/runs/odydiags-checkr3d-128x64.txt`; the unmatched runs are `software/ucode/runs/odydiags-blend-*.txt` and `software/ucode/runs/odydiags-checkr3d-1280x1024*.txt`.

## Frames that match

| Test | Stream (`odydiags` 6.5.15) | Frame | CRC-32 built | `csumlist` | Pixels differing |
|---|---|---|---|---|---|
| points | `__clog_pts` 0x10459aa0 | `points.SUM` | 3f302c5b | 3f302c5b | 0 |
| points | `__clog_pts_small` 0x1048d330 | `points.sml` | f00fd871 | f00fd871 | 0 |
| lines | `__clog_lines` 0x103d2390 | `lines.SUM` | 19e3f918 | 19e3f918 | 0 |
| lines | `__clog_lines_small` 0x10405d00 | `lines.sml` | bad6d581 | bad6d581 | 0 |
| triangle | `__clog_tri` 0x104bb6f0 | `triangle.SUM` | 5f59f531 | 5f59f531 | 0 |
| triangle | `__clog_tri_small` 0x104eed60 | `triangle.sml` | 5cb6222e | 5cb6222e | 0 |
| alpha | `__clog_alpha` 0x100d8630 | `alpha.SUM` | ab42896a | ab42896a | 0 |
| alpha | `__clog_alpha_small` 0x101283a0 | `alpha.sml` | 3d08ff2d | 3d08ff2d | 0 |
| checkr3d | `__clog_chk3d_small` 0x1025f330 | `checkr3d.sml` | 4bb39aca | 4bb39aca | 0 |

The 128 x 64 streams name a microcode layout no held image has; the runs substitute routines 214, 224 and 234 of `diagxform.bin` (the points test in `ucode/buzz_isa.md`), and 243, 255 and 267 for the textured stream.

### What differs in the 128 x 64 streams

Question: which command words and register values of the small streams differ from the large ones, and is the cause a different geometry program, a different microcode load or a different context set-up? Answer: the **entry opcodes** and the **sequencer start values**, which together name a different routine layout in the geometry microcode (a different microcode load or program build), while the context set-up is the same in kind. This is Odyssey (VPro) geometry-engine work, not the GR2 Express one the same words are sometimes confused with. The facts below are carried from a secondary reading of the same stored streams (the `points`, `lines`, `triangle` and `alpha` tests and `checkr3d`, in all six tests at both sizes); the `odydiags` program and its stored streams (on the Internal Support Tools 2.7 disc) are not in the held root, so they could not be re-read and each is **inferred** here; the streams would confirm them.

- Six entry opcodes, with their count and flag bits unchanged, move by exactly `0xc5` in the opcode field (large to small): `0x9080bdc8` to `0x9080be8d` (the 16-float store into the matrix table, the commonest, 45 uses), `0x908091df` to `0x908092a4` (a four-float store), `0x9080bda2` and `0x9000bda2` to `0x9080be67` and `0x9000be67` (the parameter-memory table group), `0x908091ea` to `0x908092af`, `0x908091bb` to `0x90809280` (a clip-plane word) and `0x8f80a92f` to `0x8f80a9f4` (a ten-operand clear-rectangle record). Opcodes below `0x100` (the vertex and attribute formats, `0x015` and `0x800`) do not move. The opcode `0x116` never occurs in the small streams, so where it would sit is unknown, and adding `0xc5` to it is not licensed.
- Sequencer values (a register-select word is `(register << 24) | 0x8000 | encoded value`): register `0x29`, the vertex routine start, goes from 214 (`0x290080d6`) to 1180 (`0x2980809c`); register `0x2a`, the loop entry, 224 to 1192; register `0x2c`, the exit entry, 234 to 1204; the data-load start 410 to 607 (the `0xc5` shift again); the head of the set-up list 515 to 495; the routine list `1057, 515, 1125` to `786, 797, 495, 495` (a fourth slot only in the small streams). The program entries move by +966, +968 and +970 and the head and list do not shift uniformly, so the small streams name a **different routine layout**, not a uniform offset (inferred). The same loop and exit entries follow the start in the same order in both sizes.
- Per-opcode use counts and first word offsets, large / small (decoded stream, vendor simulation): `0x9080bdc8` 45 uses, first at 744 / 757; `0x908091df` 21, 762 / 775; `0x9080bda2` 30, 51 / 46 (and `0x9000bda2` once, at table index 160: large 231, small 226); `0x908091ea` 3, 1316 / 1341; `0x908091bb` 2, 2550 / 2496; `0x8f80a92f` 4, 4124 / 3904. Register `0x2a` is `0x2a0080e0` (224) large and `0x2a8080a8` (1192) small; register `0x2c` is `0x2c0080ea` (234) and `0x2c8080b4` (1204). The set-up head runs with register `0x33` set and the word `0x90808800` plus two zeros (large words 2694 to 2696, small 2628 to 2630); register `0x33` is 2 in the large stream and 4 in the small, the list position plus one (the head is list entry 1 large and 3 small; **inferred**). The register-`0x60` routine list is written at words 2582 to 2587 large and 2528 to 2535 small.
- The textured small stream selects the same triple 1180, 1192, 1204 as its untextured clear, with block `0x005` as the only difference; the large one selects 243, 255, 267. The small layout therefore does not pick a textured program by entry value (inferred).

Unknown: which microcode image carries the small layout (none held), settled by the 128 x 64 build of the diagnostics' own microcode or a capture of it loaded.

#### Small streams in detail

Grades below are the Origami datasheet's: **established** means read from the decoded streams, the shipped `odydiags` program and the shipped microcode in that reading. The `odydiags` files are not in the held root, so each fact here is carried at that second-hand reading; the first bullet's "inferred" above is this page's more cautious grade for the same facts. Both streams are the vendor simulator's recordings, not board traffic.

- **The recorded values are data. established.** Each stream's replay is a straight-line `odydiags` function: one call to the program's board-write routine (`0x10532510`) per recorded store (the points test's small stream function at `0x1048d330` makes 5,485 calls, the large one at `0x10459aa0` 5,987), every address and value a constant built from immediates, and short polling loops on a status word (eight in the small function; twenty-four in the large, twelve pairs of a wait on bits 15:7 and a wait on the low seven bits). Nothing computes a value from the screen size. The program chooses the large stream only when the screen-width halfword equals 0x500 (1280), otherwise the small one (the points test's chooser at `0x10521a00`), and names one microcode path, `./ucode/diagxform.bin`; the package ships no second image. Decoded word counts (large, small): points 5,961 and 5,466; lines 5,973 and 5,478; triangle 6,009 and 5,514; alpha 9,591 and 8,606; blend 12,311 and 11,079; checkerboard 5,302 and 5,002.
- **Same in both sizes. established.** Every vertex, colour and texture coordinate word and operands; the primitive begin and end words and types; the block 0x005 path word (0x2000, and 0x2420 for the textured quads); the matrix-table indices selected through register 0x34; the data-memory loads (`0x8e809015`); the 24 groups of four-word data loads through register 0x32; the constant matrices (identity, two 0.5 offset rows, the -6144 and 4294967296.0 projection words). The small scene is the same object-space scene drawn into a window one tenth as wide and one sixteenth as tall.
- **Framing. established.** The decoded streams in the evidence copy treat the 16 words after `0x9000bda2` as operands. After the light select `0x31008140` they are commands (the bit-23-clear rule). Each of the large stream's six clip pushes (words 23, 1364, 1693, 2889, 3080 and 3513 of the points stream) is `0x10019`, `0x10841` (0, 0), `0x10840` and `0x1204b` with eight operands. The same word at table index 160 (word 231 large, 226 small) is followed by 16 zeros either way. A replay must frame those words as commands, not data.
- **Size-dependent operands, large to small. established values; scale relations inferred** (the simulator derived them from the window size and not the scene: the object-space coordinates and colours are identical).

| Word | Operand | Large | Small | Reading |
|---|---|---|---|---|
| `0x0001081d` scissor (whole window) | x, y limits | `0x4ff`, `0x3ff` | `0x7f`, `0x3f` | frame size minus 1 |
| `0x0001081d` panels | x, y limits | `0x27f`/`0x1ff`, `0x2804ff`, `0x1a9`, `0x1155` | `0x3f`/`0x1f`, `0x4007f`, `0x29`, `0x1015` | the same box scaled by the window ratio (x by 10, y by 16) and truncated; `0x1a9` to `0x29` (alpha stream only) is one below plain truncation (425 / 10 = 42), so the rule is not exact |
| `0x0001204b` window rectangle | operand 1 | `0x4ff3ff` | `0x7f03f` | x1 and y1 inclusive |
| `0x00010456` | operand | `0x400` | `0x40` | the frame height (1024, 64); the block's layout is unknown (**inferred**) |
| `0x8080c800` clear quad (type 7) | x, y of three corners | `0, 0x400`, `0x500, 0x400`, `0x500, 0` | `0, 0x40`, `0x80, 0x40`, `0x80, 0` | full window 1280 x 1024 or 128 x 64 |
| `0x8f80a92f` or `0x8f80a9f4` | operands 7, 8 | `1280.0`, `1024.0` | `128.0`, `64.0` | clear-rectangle extent |
| `0x00011017` drawable select | operand 1 | `0x50` | `0x8` | width in 16-pixel units (**inferred**) |
| `0x00011017` | operand 0, drawing form | `0xa2000` | `0x3000` | buffer base in 16-byte units (**inferred** from the arithmetic): at the start-up layout 128 KB plus the depth-8 frame buffer (10 MB at 1280 x 1024, 64 KB at 128 x 64) is 0xa2000 (0x3000), the overlay region's start ([measured.md](measured.md#4-the-frame-buffer-the-driver-configures-traced-driver-in-iris), [memory-layout.md](../board/memory-layout.md)) |
| `0x00010840` | operand 0 | `0xa2000` | `0x3000` | the same base |
| `0x00011017` | operand 2 | `0x20004850`, `0x4850`, `0x80804850`, `0xa0804850`, `0x20000000` | the same with bit 24 set (`0x21004850`, `0x1004850`, ...); `0x4950`, `0x804950`, `0x80080`, `0x800000` unchanged | meaning of bit 24 **unknown** |
| `0x00010e80` to `0x00010e83` level descriptors (checkerboard only) | first operand of each | `0xca800`, 0, 0, `0x1fffff00` | `0x3800`, `0x10`, 3, 0 | operand 0 sits one colour frame above the buffer base (large `0xa2000` + `0x28000` + `0x800`; small `0x3000` + `0x400` + `0x400`, in 16-byte units, **inferred**: `0x28000` is the 2 bytes per pixel overlay size, 2.5 MB, and `0x400` is 16 KB, 128 x 64 x 2); the gaps differ and the first operands of the second to fourth are **unknown** |
| matrix-table store `0x1c8` or `0x28d`, window-scale words | words 0, 3, 5, 7 of the viewport store | `640, 640, -512, 511.99609` | `64, 64, -32, 31.996094` | x terms divided by 10, y terms by 16 |
| projection store | | `1600, -640, 600` and `-1280, -511.99609, -480` | `160, -64, 60` and `-80, -31.996094, -30` | x terms by 10, y terms by 16 (the middle one keeps the 1/256 bias); z and w terms (`215041.88`, `53760.469`, `1200`) unchanged |
| y-offset words | | `511.99609`, `1023.9961` | `31.996094`, `63.996094` | the 1/256 bias stays (frame height minus 1/256) |

- **Setup sent in one size only. established.** *Clip push:* the large stream sends six (`0x31008140`, `0x9000bda2`, `0x10019`, `0x10841` (0, 0), `0x10840` (`0xa2000`, `0xff00`), `0x1204b` with four empty rectangles (`0x1001, 0` four times), then `0x31008000` or `0x31008141` and `0x90008116`; the first at words 22 to 49, the second at 1363 to 1390). The small stream never sends `0x31008140` outside the table group, nor `0x9000bda2` outside it, nor `0x90008116`; it sends the blocks bare (`0x1204b` with eight zeros at 7, `0x10840` (`0x3000`, `0xff00`) at 31, `0x10841` (0, 0) at 34, then the `0x608` to `0x60b` writes at 37 to 44). Whether the board ends in the same state is **inferred**, not shown. *Table group at index 0x140:* the large table restore skips it (the clip push uses it) and sends 30 groups; the small restore sends 31 zero groups including 0x140; both skip 0x1e0. *Microcode rewrites:* the large points stream sends 44 instruction writes: two rewrites of record 0 (at words 1341 to 1347 and 2680, halfwords `0x04a4 0x0000 0x0120 0xc000 0x0008 0x0000`, which is `diagxform.bin`'s own record 0, a restore of a previously patched record) and 42 writes of an idle record with end mark 2 at address 1125 (`0x27808065`, `0x0002`, `0x0008`, zeros). The small points stream has five `0x27008000` words, all in register-reset blocks (844 first), no `0x27808065` and no halfword words: it rewrites no instruction (**inferred**: the small layout's list ends in a null routine, 495 listed twice, where the large list needs the patched 1125). *Fog block and copy prefix:* `0x0001181a` (six operands) occurs ten times in the large points stream (first at 1082, all zero; later `0x784444` or `0xad3386`) and twice in the small (1092 zeros, 2683 `0x784444`); `0x00010658` (`0x120000`) occurs six times in the large (first at 1332) and never in the small; the first is block 0x01a (fog), the second the copy-prefix block with role **unknown**. *Settle groups and drawable selects:* the large points stream has 84 more `0x10046` fillers (528 against 444), 25 more `0x10443` waits and five more `0x10019` flushes; the small sends 17 more `0x00011017` selects (41 against 24) in triples (first at 1166, 1171, 1176: `0 0 0 0`, `0 0 0x800000 0`, `0 0 0 0`), the swap sequence's held, zero and bit-23 forms (**inferred**). *Polling thresholds:* the large points stream polls a status word with limits 0x10 to 0x18 (low seven bits), the small one 0x20 to 0x40; polls are not in the recorded stream; which board register the word is: **unknown**.
- **Clear-rectangle state. established.** The four full-window clear panels (type 0xa) set different raster state. Large: block 0x004 = 0x1b200 (bit 16 depth test, bit 15 stencil test, bit 13 of unknown effect, bit 12 flat shading, bit 9 cull back) with block 0x020 (depth function) = 7 (always). Small: 0x004 = 0x3200 and 0x020 = 1, so no depth or stencil test and a different depth function. The large stream also sets block 0x004 bit 20 (colour logic op, 0x100000) once before its first primitive (word 1487); the small writes 0 there. In the points stream blocks 0x015, 0x01f and 0x020 are written 14, 10 and 13 times in the large stream and 6, 2 and 5 in the small; word `0x000004b0` carries `0x13c11` twice in the large stream where the small writes 0; the small sends `0x310081e0` three times to the large one's once. Their roles are not graded. Whether either choice protects earlier panels from a later clear: **unknown**.
- **Are the small streams runnable on the shipped image? established: no.** None of the small streams' entry values (495, 500, 607, 615, 640, 653, 676, 687, 786, 797, 1180, 1192, 1204) is a routine start in `diagxform.bin`, the 6.5.30m `buzz_xform.bin` image or the kernel's copy: in every one the record five before the entry carries no end mark, and routine starts follow an end mark five records back. In `diagxform.bin` every large-stream entry that is not a loop mark (214, 278, 303, 410, 418, 443, 456, 479, 490, 515, 1057, 1125) does, and in all three images 214, 410, 456 and 515 do. **Inferred:** a 128 x 64 replay against the shipped image would start the 0x28d, 0x2a4 and sequencer entries mid-routine, so the small frames are simulator output of a different microcode build; with the program's own selection rule only width 1280 runs the large stream, so no board run of the small streams is implied. Not observed: no board or guest ran `odydiags` at that size. That the rebuild matches the small points, lines, triangle, alpha and checkerboard frames (the survey has no blend column) by substituting 214/224/234 (243/255/267) shows the computed words are equal, not that the layouts agree.
- **What a replay must implement (model choices on established values).** Accept `0x28d`, `0x2a4`, `0x267`, `0x280`, `0x2af` and `0x1f4` as `0x1c8`, `0x1df`, `0x1a2`, `0x1bb`, `0x1ea` and `0x12f`, unconditionally only while nothing else lives at those values (otherwise key the alias on register 0x29 = 1180 or 607); do not alias `0x116`. Treat register 0x29/0x2a/0x2c = 1180/1192/1204 as the same transform program as 214/224/234 and 607 and 495 as the data loader (410) and set-up head (515); select the textured behaviour from block 0x005 (0x2420), not from entry values. Accept four 0x60 writes at slots 0 to 3 (786, 797, 495, 495) and 0x33 = 4 and treat the values as opaque (validating them against the large layout rejects every small stream). The small streams need no handling of 0x27 or 0x40 words beyond the start-up reset. Window operands are plain data at the new size. Accept buffer base 0x3000, width 8 and bit 24 of the select's third word, keep and trace the bit, do not act on it. Accept bare 0x10840, 0x10841 and 0x1204b without the clip push and without 0x90008116. State whether a clear of the whole window per panel keeps earlier panels before scoring the small alpha and blend frames. Scoring gains once the above replay: `checkr3d.sml` separates truncation from rounding (nearest 1/256 moves 5 pixels, truncation to 1/128 moves 6, no rounding 4) and `points.sml` the single-step-low reciprocal (26 pixels); none of that is hardware evidence.
- **Unknown, with what would settle it.** The microcode layout behind 1180, 1192, 1204, 495, 607, 786 and 797, and where opcode 0x116 sits (a transform-program build that matches these entries, or a board trace of the same stream); bit 24 of the select's third word (the buffer-descriptor trace); whether the polling thresholds name a board register.

## The state these tests draw under

- **established** (stream decode, `--dump`): the points, lines and triangle tests use one transform program (214, 224, 234, unlit), flat white colour (1.0 in all four components, word 0xc580d015, sent before the primitives), every vertex at z = 0 with w = 1200 after the matrix, block 0x01d scissor boxes covering one screen quarter each, and the primitive word 0x00014400 with operand 0 (points: 15 vertices in six primitives), 1 (lines: 18 vertices, nine segments) or 4 (triangles: 27 vertices, nine triangles). The lines test sends no line-width word other than those the points test sends too, so its lines are the default width.
- The alpha test draws eight groups of four 26.625 x 21.3 pixel quads (primitive type 7), one group per screen ninth, each quad in one flat colour: (1, 0.1, 0.2, 0.3), (1, 0.5, 0.2, 0.5), (0.3, 1, 0.6, 0.7) and (0.1, 0.2, 1, 1), sent by word 0xc580d015 inside the primitive. Before each group it sets block 0x01e ([`tokens.md`](tokens.md)) to one comparison with reference 0x800 (0.5): LEQUAL, EQUAL, GEQUAL, GREATER, NOTEQUAL, LESS, ALWAYS and NEVER in that order. Its x positions fall on multiples of 1/8 (186.375, 213.0, 239.625) and its y positions on 1/256 (150.18359375, 171.49609375).
- Window positions: x lands on whole numbers (320, 370, 420, 470, 1010, 1060, 1110 on the large screen; 32 to 47 on the small) and y lands 1/256 below a whole number (135.99609375) or, on the small screen, 1/256 below a half (8.49609375), from the driver's 1/256 bias in the matrix's y offset. Two lines end at y = 173.329427... and 685.329427..., and the small screen's at 10.829427... and 42.829427... .
- **Not modelled**: the clears (primitive type 0xa, word 0x8f80a92f) are taken to leave zero, which every stored frame's background shows; depth (every z is equal and no primitives overlap); colour reaching the frame other than through the vertex colour word (the reading of program 214 to 234 outputs no colour word, so colour takes a path these runs do not cover).

## Rules

### Degenerate matrices and rectangles

- **A combined matrix with a zero x or y row. inferred.** The library loads such a matrix before a window exists, and a context that never loaded one has zeros in its saved copy. Every vertex then maps to one window point: triangles and lines have zero area and light no pixel under the centre-sampling rules above, while a point still lights the pixel at that position. No capture shows the board's output for this case.
- **Rectangles go through the depth stage. established for the clear, inferred otherwise.** `__glOdysseyClear` draws its `0x8f80a944` rectangle after setting the depth-test and stencil-test bits of the raster word and loading the depth function, and relies on the rectangle's constant z being written through the depth stage (read from the routine's stores). That a rectangle drawn under another comparison is tested per pixel against its constant z is **inferred**; no shipped software exercises it.

### Position precision

- **established**, `checkr3d.sml` (survey rows "positions to nearest 1/N" and "positions truncated to 1/N"): the rasteriser truncates each window x and y toward minus infinity to a multiple of 1/256 pixel, and uses that position both for coverage and for interpolation. Rounding to the nearest 1/256 instead moves 5 pixels, truncating to 1/128 moves 6, to 1/512 or 1/1024 moves 3, and leaving positions unrounded moves 4. Every moved pixel lies next to a texel boundary of the checkerboard, where a few thousandths of a pixel in a vertex position decide the texel.
- **established**, the eight earlier frames, as bounds that the rule above meets: rounding to the nearest 1/128 or coarser moves 22 pixels in `points.SUM` (y = 647.996 becomes 648), 5 to 10 in `points.sml` and `triangle.sml` (y = 8.496 becomes 8.5, a pixel centre on an edge), and 324 to 490 in `alpha.SUM`; truncation to 1/8 or coarser fails `triangle.SUM` (100 pixels), and coarser grids fail every lines, triangle and alpha frame. Those frames alone accept truncation to 1/16 or finer and rounding to 1/256 or finer.
- **established**, `points.SUM` and `points.sml` (row "positions one single step low, truncated 1/256"): x reaches the rasteriser as exactly 470.0 for the vertices that land on a whole column. One single-precision step below (469.99997, as a truncated 1/w would leave it) truncates to 469.99609 and moves 28 and 26 pixels. So the transform's 1/w and the window scale give these positions exactly.
- The data's own 1/256 offsets (the driver's y bias) sit on the grid, so truncation leaves them unchanged.

### Vertex snap: truncation or rounding

Question: does the 1/256 window-position conversion truncate or round to nearest? Answer, in two grades.

- **established** (vendor simulation): the vendor simulator's stored frame `checkr3d.sml` (128 x 64, CRC matches `csumlist.sml`) is rebuilt exactly with truncation toward minus infinity to 1/256. Rounding to nearest 1/256 instead leaves 5 pixels wrong. This is the one stored frame that separates the two, and the other rules in the rebuild (texel index, perspective sampling) were fitted on the same frame.
- **inferred**: the board does the same. The frames are simulator output, and the diagnostic's premise that the board matches it is not shown by any frame. Only `checkr3d.SUM` (1280 x 1024) is not working; the small frame matches and carries the evidence above.
- **unknown**: the tie rule of a round-to-nearest variant (the survey row does not say), and any rounding mode named by a register (`registers.toml` and `BUZZ.h` name none). Routes tried: every stored frame, the block and word tables, the driver's matrix and viewport code, US 6,259,460, the IRIX source (no Odyssey GL driver in it). Would be settled by a frame with vertices between 1/256 steps, below.

Sources examined, and whether each separates the two:

| Source | Separates? |
|---|---|
| `checkr3d.sml` (survey rows "positions to nearest 1/256", "positions truncated to 1/256") | Yes: 5 pixels against 0. Positions are fractional there, next to texel boundaries. |
| `points`, `lines`, `triangle`, `alpha` at both sizes | No: both variants give 0 differing pixels. Vertices already sit on the 1/256 grid (whole x, y 1/256 below a whole or half). |
| `checkr3d.SUM` | No: unmatched (the file's CRC differs from the list's; 29 pixels differ even with texel index 32 limited to 31). |
| `aapts`, `aalines` | No: stored, not rebuilt. |
| US 6,259,460 | No: the parser "snaps vertices to grid", the grid is not stated, no rounding rule. |
| `GL_SUBPIXEL_BITS` 3 from the driver ([measured.md](measured.md)) | No: a reported limit, not a conversion rule. |
| `registers.toml`, `BUZZ.h`, `tokens.md` | No: no position-rounding register or field. The host's 12-bit colour conversion truncates, which says nothing about positions. |
| `__glSnapXLeft`, `__glSnapXRight` in libGLcore (host software rasteriser) | Not read for this question; a host fallback would not settle the board's rule. |

A new discriminator would be a frame with vertices that land between 1/256 steps: another fractional-position `odydiags` stream (none is held) or a board read-back.

### Points

- **established**, `points.SUM`, `points.sml` (points test, `ucode/buzz_isa.md`): a point of the default size lights the one pixel (floor x, floor y). A point at x = 470.0 exactly lights column 470, so a point on a pixel's left edge belongs to that pixel.

### Line pixel selection

- **established**, `lines.SUM`, `lines.sml`: a one-pixel line lights one pixel per column if |dx| >= |dy| (x-major), else one per row (y-major). The columns (or rows) lit are those whose centre i + 0.5 lies between the two ends. Running instead from the pixel holding the first end to the one before the pixel holding the last end, as an integer line walk from truncated ends would, differs by 9 and 10 pixels.
- **established**, same frames: in each lit column the row is the one holding the line's y at that column's centre (and in each lit row, the column holding x at the row's centre).
- **established**, `lines.SUM` (491 pixels) and `lines.sml` (27 pixels): when the line crosses a centre exactly on a pixel edge, the lower pixel takes it: the vertical lines at x = 470.0, 420.0 and 370.0 light columns 469, 419 and 369. The pixel index is ceil(v) - 1, not floor(v). Points and lines therefore treat an exact edge oppositely: a point at x = 470.0 lights column 470, a line at x = 470.0 lights column 469. This holds given x arrives as exactly 470.0, which the points frames require (position precision, above); with x one single step low and unrounded, both line tie rules match and the points frames fail. Tested on the minor axis x of y-major lines only; no x-major line in these streams crosses a row edge exactly, so the tie on the minor axis y is **not tested**.
- Whether the end pixels are included when a centre falls exactly on an end: **not tested**. No end lies on a centre (ends are whole in x and 1/256 off a whole or half in y).
- **established** as a bound, `lines.SUM`: if the minor coordinate is stepped from the first end by a slope kept to n fraction bits, the frame needs n >= 12 (rows "line: slope to nearest 1/N": 20, 18 and 12 pixels differ at 6, 8 and 10 bits; 12 and 14 bits match; floored at 8 bits, 18 pixels). Exact arithmetic on the snapped ends matches. The slopes here are 0.8 and 0.5, so this bounds the step's precision only for those slopes, under that stepping model.
- Line width above one, stipple, and the last-pixel rule for connected strips: **not tested** (every test line is width one and the stream draws separate segments).

### Triangle coverage

- **established**, `triangle.SUM` (220 pixels) and `triangle.sml` (22 pixels): a triangle lights every pixel whose centre (i + 0.5, j + 0.5) is inside it. Sampling the pixel's lower-left corner instead fails.
- The rule for a centre exactly on an edge (top-left or another): **not tested**. With positions on the 1/256 grid no centre falls on an edge in either stream, and keeping or dropping every edge centre gives the same frames. The small stream would test it only under a coarse position grid, which the position rules above exclude.
- **established**, `alpha.SUM` (702 pixels) and `alpha.sml` (62): the same centre rule covers quadrilaterals, drawn as the triangles (0, 1, 2) and (0, 2, 3); sampling the corner fails. The shared diagonal never passes through a centre, so how a quad's diagonal is tied is **not tested**.
- Fill colour: flat over the whole primitive in every fitted test. Colour interpolation, depth interpolation and their precision: **not tested** (one colour, one depth).
- Dither: **not tested** (one colour, at full intensity).

### Colour as stored

- **established**, `alpha.SUM` and `alpha.sml`: a frame pixel holds red in bits 31:24, green in 23:16, blue in 15:8 and alpha in 7:0. Each component is floor(256 c), limited to 255. The tested values give 0.1 -> 0x19, 0.2 -> 0x33, 0.3 -> 0x4c, 0.5 -> 0x80, 0.6 -> 0x99, 0.7 -> 0xb3 and 1.0 -> 0xff. Rounding 255 c to nearest instead moves 7020 and 60 pixels (0.1 would give 0x1a); floor(255 c) moves 4644 and 36 (0.5 would give 0x7f). 0.5 lands exactly on a step (256 x 0.5 = 128) and takes it; every other tested value lies at least 0.2 of a step from a boundary (25.6, 51.2, 76.8, 153.6, 179.2). So the frames fit floor(256 c + b) for any bias b from 0 up to 0.2, and values below 0.1 or above 1 are not tested.
- Flat colour comes from the last colour word before the vertex; every primitive in these tests has one colour, so which vertex supplies a flat primitive's colour is **not tested**.

### Alpha test

- **established**, `alpha.SUM` and `alpha.sml`: block 0x01e's comparison and reference act as [`tokens.md`](tokens.md) reads them. Under reference 0.5, LEQUAL passes alphas 0.3 and 0.5, EQUAL passes 0.5 only, GEQUAL passes 0.5, 0.7 and 1.0, GREATER 0.7 and 1.0, NOTEQUAL 0.3, 0.7 and 1.0, LESS 0.3, ALWAYS all four and NEVER none; a rejected fragment leaves the frame unchanged. Alpha 0.5 equals reference 0x800.
- The precision at which alpha meets the reference: **not tested**. Comparing floor(256 a) with the reference's top eight bits and comparing the unconverted alpha with reference / 4096 give the same frames, since no tested alpha lies within 1/256 of 0.5 other than 0.5 itself.
- **The library's encoding of the reference**, `__glOdyim_AlphaFunc` (0x0d95aea0, 320 bytes, the attribute module), read in full: the reference is clamped to [0, 1]; a reference of 1.0 or more is sent as 4095 (the single 0x457ff000), anything else as the truncation of reference x 4096; the result is masked to 12 bits and merged under the comparison in bits 14:12 of the word at context +31784, which block `0x01e` carries. So 1.0 is 4095 and 0.5 is 2048 (0x800); a reference of 0.99999 is 4095 too (truncation of 4095.96).
- **How the board reads that field**, **inferred (vendor simulation)**: the frames reject a decode of field / 4095 and accept field / 4096 or a comparison in 12-bit steps. With reference 0x800, alpha 0.5 passes EQUAL and GEQUAL and fails GREATER, which field / 4095 (0.50012) would turn into a failed EQUAL and a failed GEQUAL. Of the two that survive, the 12-bit comparison, min(4095, floor(4096 a)) against the field, is the one under which the library's choice of 4095 for 1.0 gives GL's answers: alpha 1.0 fails GREATER against a reference of 1.0 and passes GEQUAL. A float comparison of alpha against field / 4096 would pass GREATER (1.0 > 0.99976). That the board holds fragment alpha in 12 bits is the white paper's 12-bit colour path read for this board; no frame tests an alpha within 1/256 of a reference other than 0.5. **Unknown:** whether the quantisation truncates or rounds; floor(4096 a) is what the library's own encoder does.

### Texturing

From the `checkr3d` frames (`--test checkr3d`, `software/ucode/runs/odydiags-checkr3d-*.txt`).

- The stream (`__clog_chk3d` 0x10231f40, `__clog_chk3d_small` 0x1025f330), **established** by stream decode: three squares, 40 units on a side at z = -20, 0 and 20, drawn as primitive type 9 in that order through program 243, 255, 267, with texture coordinates (0, 0), (1, 0), (1, 1), (0, 1) in s and t and r = 0, 0.5 and 1 (word 0xc380cc23). Block 0x016 sets TEXMODE0 0x080014a5 (log2 size 5 on all three axes), TEXMODE1 to 3 = 32 and TEXMODE4 0x13002a00: GL_CLAMP on s, t and r, filter field 0 (`BUZZ.h`, TEXMODE0 to TEXMODE4). No depth test applies; each square overwrites the one before where they overlap.
- The texture: **established** (`odydiags` data at `texbuf`, 0x1061fd00, 131072 bytes, which `chk3d_dmas` sends in 32 transfers): 32 x 32 x 32 texels, texel (s, t, r) at word s + 32 t + 1024 r, yellow 0xffff00ff where s/4 + t/4 + r/4 (integer division) is odd and blue 0x0000ffff where it is even.
- The program's output words: **established**, `checkr3d.sml`: words 3, 4 and 5 are s, t and r times 1/w, 7 the depth, 8 and 9 the window x and y, and each vertex's 1/w leaves as word 6 one pass ahead of its other words.
- Coverage: **established**, `checkr3d.sml` (147 pixels with the corner sample): polygons are drawn as the fans (0, 1, 2), (0, 2, 3), each covering the pixels whose centres are inside, as for triangles.
- Sampling: **established**, `checkr3d.sml`: each covered pixel takes the nearest texel, floor(32 u) on each axis, at the perspective-correct (s, t, r) of its centre, from the truncated vertex positions (above), and the pixel takes the texel's colour. The vertex colour is white, so replacing and modulating are **not tested**.
- Exactness of the divide: **established**, `checkr3d.sml`: where a coordinate is the same at all three vertices (r = 0.5 and r = 1 here), it reaches the sampler exactly. Evaluating s q, t q, r q and q as planes and dividing gives this, since the r q plane is then r times the q plane; summing weighted vertex values in double precision instead leaves r one step below 0.5 or 1 in 111 pixels, which then take slice 15 or 31.
- Index 32: **established**, `checkr3d.sml` (row "texture: index 32 limited to 31", 480 pixels): under GL_CLAMP with the clamp limit at the whole level (32, `BUZZ.h` TEXMODE1, "the default value is the whole level size, not size - 1"), r = 1.0 gives texel index 32, and the frame shows slice 0 there, as an index taken modulo 32 gives. Holding the index at 31 moves all 480 pixels of that square. This is the simulator's rule for an index of exactly 32 under this state; how the board treats a coordinate above 1 is **not tested** (no coordinate in either stream exceeds 1).

## Fitted without a match

### The large checkerboard frame

The same rules rebuild `checkr3d.SUM` with 76,795 pixels different, CRC-32 0x1a803799 against `csumlist` 0x2bb8d20c. The stored frame's own CRC is 0x1f9ba6f3, so the file and the list come from different runs of the simulator.

- **inferred**: the stored frame takes slice 31 for the r = 1 square, the opposite of `checkr3d.sml`. With the index limited to 31 (`--texel-edge`) the frame differs in 29 pixels (`software/ucode/runs/odydiags-checkr3d-1280x1024-texel-edge.txt`), and each of those lies within 0.0007 of a texel of a cell boundary, where single-precision rounding in the simulator decides the side. The stored frame therefore fits a simulator run that limited index 32 to 31; `checkr3d.sml` and the 128 x 64 list fit one that wrapped it.
- `csumlist`'s 0x2bb8d20c is not reached. The CRC is linear, so for any set of uncertain pixels it can be tested whether some choice among them gives the listed value. Tried and none does: the stored frame with any of its 20 pixels outside the r = 1 square changed to the rebuilt value, together with the r = 1 square in either slice; the rebuilt frame with any of the 23 pixels on which the stored frame or three arithmetic orders (planes about the first vertex or about the origin, and stepping along each row in single precision) disagree; and rebuilt frames whose divide uses a reciprocal held to 8 to 24 bits, rounded down, to nearest or up, which put the r = 1 square on slice 0, slice 31 or a mixture.

### The blend frames

These come from the `blend` frames, which the script does not rebuild exactly (`--test blend`: 12598 of 1,310,720 pixels differ in `blend.SUM`, CRC-32 0xb415d70e against 0x3d3662c0; 83 in `blend.sml`). They stay **inferred**, with the counts given.

The stream: nine panels, each two quads in perspective (1/w from 0.0138 to 0.0212) with a colour per vertex, the first in (0, 0, 0, 0), (1, 0, 0, 0.5), (0, 1, 0, 1), (0, 0, 1, 0.5) and the second, drawn about six rows higher, in (0, 0, 0, 0), (0.5, 0.5, 0.5, 0), (0.5, 0.5, 0.5, 1), (1, 1, 1, 1). The first quad of each panel is drawn with block 0x004 = 0x2200; the second with 0x22200 (bit 17 set) and block 0x022 set to 0 to 7 in turn, the first panel drawing both quads plainly. Depth word 0x020 is 1 throughout and bit 16 of block 0x004 is clear, so no depth test applies. The panels are whole-pixel translations of one another (426 and 341 pixels), and the stored frame repeats the first quad identically in all nine panels where nothing else is drawn over it, so the colour arithmetic depends on positions relative to the primitive, not on where it sits on the screen.

#### Colour interpolation

- **inferred**, `blend.SUM` first panel (13934 pixels, no logic operation): colour is interpolated with perspective correction from the vertex colours and 1/w, sampled at pixel centres from the truncated vertex positions, each quad as the triangles (0, 1, 2) and (0, 2, 3), then stored as floor(256 c). That model leaves 1070 pixels different, each by one step in one or more bytes; the truncated positions also settle the one coverage difference the rounded positions left (pixel (204, 214), 0.0008 pixel inside an edge). Interpolating linearly in screen space leaves 13927 different; splitting the quads as (0, 1, 3) and (1, 2, 3) leaves 13803; sampling 0.05 pixel off the centre in x or y leaves 1519 to 3276.
- **inferred**: the residue has a structure. `--residue` (`software/ucode/runs/odydiags-blend-residue.txt`) gives, per triangle and component of the first panel and split at the value 0.5, the range of offsets from the exact value (in output steps) that every stored byte allows. Alpha of the second quad's triangle (0, 2, 3), which is the whole weight of the two vertices other than the first, takes +0.060 to +0.062 below 0.5 and 0.000 from 0.5 (6284 pixels). Red, green and blue of the second quad's triangle (0, 1, 2), half that weight and all below 0.5, take +0.063 to +0.065 (5981 pixels). So a value below 0.5 reads 1/16 of a step higher than one from 0.5, as a value held in sixteenths of a step as a signed offset from 0.5 and truncated toward zero would read. Where the value is the weight of the quad's third vertex alone (the vertex with the largest 1/w and the lowest y in every panel: green of both first-quad triangles, alpha of the second quad's triangle (0, 1, 2)), the offset is about 0 below 0.5 and -0.056 to -0.073 from it (a few of the second quad's alpha pixels next to 0.5 fit neither), which is 1/16 of a step below what the truncation alone gives in both ranges. The components that mix that weight with others (red, blue and alpha of the first quad, red, green and blue of the second quad's triangle (0, 2, 3)) admit no single offset in either range.
- `--blend-fit` applies those two readings (the truncation about 0.5 in sixteenths, and 0.06/256 of weight moved from the third vertex to the other vertex that is not the first) and leaves 332 of the first panel's 13934 pixels different, 5015 in `blend.SUM` and 31 in `blend.sml` (`software/ucode/runs/odydiags-blend-fit-*.txt`). It is a fit, not a rule: the shift is not constant over a triangle (the second quad's second triangle, whose red, green and blue weigh it by one half, keeps 208 of the 332), and no arithmetic is known that produces it. Tried without a match: rounding biases from 0 to 0.08 of a step, 10- to 16-bit intermediates, 12-bit vertex colours, a per-vertex 1/w perturbation, 1/w normalised to the largest vertex value and held to 6 to 16 bits, perspective weights held to 10 to 16 bits with any one vertex taking the remainder, plane and per-row fits of the residue, and vertex positions snapped to coarser grids for interpolation only.

#### Logic operations

- **inferred**, `blend.SUM` (`--logic`, `software/ucode/runs/odydiags-blend-logic.txt`): with block 0x004 bit 17 set, the stream's fragments combine with the frame through the logic operation of block 0x022, bit by bit over the whole 32-bit word, alpha byte included. Taking the source words from the panel drawn with GL_COPY and the destination words from the panel drawn with GL_NOOP, the GL_CLEAR, GL_AND, GL_AND_REVERSE and GL_AND_INVERTED panels hold exactly op(source, destination) where the second quad covers and the destination elsewhere (25896 pixels each, none different). GL_XOR and GL_OR differ in 70 and 58 pixels, every one of which a source one step different in some byte explains, as the colour interpolation above produces. It is inferred, not established, because the frame as a whole does not match.
- The stream sets block 0x004 bit 17, which [`tokens.md`](tokens.md) reads in the 6.5.30m library as "blending in use", and never bit 20 (`GL_COLOR_LOGIC_OP`). The test's name ("blend logic") and this behaviour fit the older blend-equation form of the logic operation (EXT_blend_logic_op), where blending is enabled and the blend equation selects the logic operation. In these streams, block 0x021 (word 0x00010c21) has first operand 0xa818 under every quad with block 0x004 bit 17 set, and block 0x022 (word 0x00010422) holds the logic operation, which differs from panel to panel: **established** for these stream values (`software/ucode/runs/odydiags-blend-state.txt`, from `retools/tools/odsy/odydiags_blend_state.py`). Block 0x021 is the blender, not only a constant colour: in the 6.5.30m N32 libGLcore, `glBlendEquationEXT` (0xd95b2f0, store at 0xd95b360) puts a 3-bit equation code in bits 15:13 of its first operand (GL_LOGIC_OP, 0xbf1, is 5; the full map is in `BUZZ.h` section 4), `glBlendFunc` (0xd95afe0, store at 0xd95b06c) puts the source factor code in bits 12:6 and the destination in bits 5:0, and only the second and third operands are the constant colour (`glBlendColorEXT`, 0xd95f100): **established** for the library's encoding. So 0xa818 is equation 5 with factor codes 0x20 and 0x18: **established** as what the library would write for those fields. That the board performs the logic operation because of equation 5 is **inferred**: the streams hold 0xa818 fixed and vary only block 0x022, so none shows another equation value, and whether the factor codes matter under equation 5 is **unknown**. The library's own `GL_COLOR_LOGIC_OP` enable takes the other route, bit 20 of block 0x004 with block 0x021 untouched (`__glOdyim_Enable`, store at 0xd9579bc; [`tokens.md`](tokens.md)), and the library sets bit 17 from `GL_BLEND` (raster-state validation at 0xd969500), with the accumulation and image-chain paths ORing it in too: **established** as stores. That a stream's bit 17 without bit 20 selects the blend-equation route is **inferred**; it fits that route but does not prove it. The OpenBSD driver (public source, `sys/arch/sgi/xbow/odyssey.c` 1.15, `odyssey_rop`) enables a logic operation the other way, writing 0x00100000 (bit 20 alone) to block 0x004 and the operation to block 0x022 before a GL_QUADS fill with whole-number corners, and restores GL_COPY after; that is the driver's expectation for bit 20, which no stored frame exercises.

### The blend frame's panels and the clear records

Moved from the Origami datasheet; same grades. Offsets are word indices into the decoded 1280 x 1024 streams, and the words below offset 4000 are the same in all six tests. The frames are the simulator's output, so a statement about the board is **inferred** unless marked.

- **Which panel draws which logic operation. established** (stream). Panel 0 (box x 0 to 425, y 1 to 341) draws both quads plain: block 0x022 = 3 (COPY) at word 4146, block 0x004 of the second quad 0x2200 (bit 17 clear). Panels 1 to 8, in drawing order, set block 0x022 to 0 CLEAR, 1 AND, 2 AND_REVERSE, 3 COPY, 4 AND_INVERTED, 5 NOOP, 6 XOR, 7 OR (words 4985, 5950, 6884, 7818, 8752, 9686, 10620, 11554) and draw the second quad with block 0x004 = 0x22200 (bit 17 set); ten plain and eight operation quads in the nine panels. Block 0x0c21's first operand is 0x200 in the set-up and 0xa818 in the eight operation panels (words 5133, 6067, 7001, 7935, 8869, 9803, 10737, 11671). Block 0x0c21's second and third operands are the constant colour (red 23:12 and green 11:0, then blue 23:12 and alpha 11:0; `glBlendColorEXT`, `0x0d95f100`).
- **How the library builds the word. established** (N32 library). `glBlendEquationEXT` and `glBlendFunc` put the equation in bits 15:13 and the factor codes in bits 12:0 (stores at `0x0d95b360` and `0x0d95b06c`; `glBlendEquationEXT` maps `GL_LOGIC_OP` to 5 at `0x0d95b42c`); the state validator builds `0x0c21` once at `0x0d9683f0`; 0xa818 is equation 5, source code 0x20, destination code 0x18. The library's own colour-logic-op enable sets block 0x004 bit 20 and leaves 0x0c21 alone (store at `0x0d9579bc`); its raster-state validation (`0x0d969500`) sets bit 17 for `GL_BLEND` with that enable off, and its accumulation and pixel-transfer paths also set bit 17 internally, so the stream's bit 17 with no bit 20 fits the blend-equation route without proving it. That the board runs the operation because bits 15:13 hold 5, and that bit 17 enables the blender under it, is **inferred**: the streams hold 0xa818 fixed and vary only 0x022. Whether the factor codes matter under equation 5: **unknown**. No word of the stream multiplies a source by a factor, so no stored frame exercises blend arithmetic (factors, multiply, rounding, a 12-bit blender intermediate); the only frames that blend with a factor are the antialiased point and line frames, which the survey does not rebuild.
- **Where the blend residue sits. established** (rebuild against the stored frame). The workspace rebuild of `blend.SUM` differs in 12,598 pixels, by panel (differing pixels; pixels over 3 steps): 0 none 1070, 0; 1 CLEAR 177, 0; 2 AND 1623, 232; 3 AND_REVERSE 1792, 248; 4 COPY 1070, 0; 5 AND_INVERTED 1549, 225; 6 NOOP 1390, 0; 7 XOR 2204, 379; 8 OR 1723, 241. The 1,325 large errors sit only in the five panels whose operation mixes source and destination bit by bit; they are not coverage or ordering errors. Taking the operation of the stored COPY and NOOP pixels instead of the rebuild's reproduces the stored output at 1311 of the 1325 pixels (all of AND, AND_REVERSE and AND_INVERTED, 370 of 379 in XOR, 236 of 241 in OR). A one-step difference at a carry boundary changes many bits under these operations, which is why the same colour residue is invisible in the plain, CLEAR, COPY and NOOP panels. The 14 left over are in XOR and OR, where the stored source itself differs from the COPY panel's at 70 and 58 pixels; the stored COPY panel equals panel 0 pixel for pixel, so a position-dependent rounding of the simulator's vertex words is a candidate (**unknown**, not tested).
- **What was fitted against panel 0's 13,934 pixels** (from exact perspective-correct colour from the vertex colours and 1/w; baseline floor(256 c) leaves 1070): floor(256 c + b) with b from 0.01 to 0.15, 1053 (b = 0.03) to 3514; vertex colours as 12-bit words (1.0 as 4095 or 4096) with the sum floored, rounded, rounded up or exact then `>> 4`, round, ceiling, `256 t / 4095` or `255 t / 4095`, 774 (sum rounded up, then `>> 4`) to about 13,900; weights rounded, truncated or rounded up to 10 to 16 bits, three weights or two with the third by subtraction, 735 best of 1,368 variants; vertex 1/w with a 6 to 14 bit mantissa, 729 best; red, green and blue plus one 12-bit low bit (1/16 of an output step), alpha unchanged, 1.0 as 4096, 556; the same with every vertex colour's 1.0 as 4095, 782; red, green and blue 1.0 as 4095 and alpha 1.0 as 4096, 500. Whole frame with the pack function changed: baseline 12,598 differing and 1,325 over three steps; plus one low bit, 10,051 and 900 (converting as round(4095 c) plus one: 10,044 and 970). In the 5,981-pixel triangle of the second quad (colours 0, 0.5, 0.5) one low bit leaves 3 pixels different per channel against 370, the range 0.062 to 0.0635 leaving 3 to 5; alpha in it keeps 151. The other triangle of that quad (114 to 134 pixels per channel with the constant) and the first quad's green (33 to 86) keep offsets that vary with the value (a few hundredths to a tenth of a step, both signs), which no constant, tested weight width, tested 12-bit conversion or tested 1/w width explains. The grey triangle's fit needs the perspective-corrected weights. **Grade:** the logic operation (bitwise over the whole 32-bit word, alpha included) and the absence of dither are **established** for the simulator; the residue's form is **unknown**; "one low bit added" is an **inferred** partial account for one triangle.
- **Dither. established** for these streams: block 0x004 bit 18 is clear in every drawn quad and clear (0x2200, 0x22200, 0x1b200); the only primitive with it set is a begin and end with no vertex (word 3753, 0x42200). What dither does on the board: **unknown**; the porting guide does not mention it, US 6,232,981 and 6,259,460 do not, and US 6,417,858 names "dithering" once among fragment operations in its background.
- **Clear records. established.** Each test sends the clear record (`0x8f80a92f`, ten operands: colour 0, 0, 0, 0, then two corners as x, y, z, (0, 0) and (1280, 1024), each with z `0x4fffffc0`; inside begin `0x4400` with operand 0xa) before every panel, and the corners are the whole window every time. Only the first clear's scissor block (0x081d) is the whole window (0x4ff, 0x3ff); every later clear carries its own panel's box. In `blend` the clears are at words 4124 (0x4ff 0x3ff), 4551 (0x1a9 0x1155: x 0 to 425, y 1 to 341), 5457, 6391, 7325, 8259, 9193, 10127, 11061 and 11995; the nine boxes are x 0 to 425, 426 to 851 and 852 to 1277 by y 1 to 341, 342 to 682 and 683 to 1023 and do not overlap. The operands read as the low limit in bits 23:12 and the high limit in bits 11:0 (**inferred**; the four matching frames rebuild exactly under that reading). `lines`, `points` and `triangle` use three quadrants (0x27f 0x1ff, 0x2804ff 0x1ff and 0x27f 0x2003ff). A whole-window clear leaves earlier panels intact only if the scissor clips it or it writes no colour; no stored frame separates the two, because every panel's clear covers pixels still zero. That the fill is clipped by the scissor like every other primitive, and writes zero inside the box (from the colour operands and the write enables), are **inferred**.
- **The select word before a clear. established** for the sender, **inferred** or **unknown** for the board. The select is block 0x017 (0x00011017); counting operands from 1, operands 1 and 4 are the two buffer locations (0x2000 and 0 here), operand 2 the tile width (0x50: 80 tiles of 16 pixels is the 1280-pixel width, **inferred**), operand 3 the descriptor word, 0x20004850 (no blend) or 0x00004850 (logic op on) for drawing. The clear's form differs from the drawing form before it by bits 31 and 23 only: 0xa0804850 before the first clear of every test but `checkr3d` (word 4102) and before panel 0's clear in `blend` (word 4529), 0x80804850 before every other clear including `checkr3d`'s only clear (select at 5077, clear at 5099). `__glOdysseyClear` (`0x0d964aa0` to `0x0d96526c`) saves the descriptor word (context +0x96a4), clears bit 23 and sets it again from the result of the kernel-fill test, sets bit 31 from a second test, marks the word dirty so the next state push sends block 0x017, and after the fill restores the saved word and marks it dirty again (the next select in `blend`, word 4208, is 0x20004850). If the kernel call that does the clear fails it clears bit 23 (bit 31 stays), re-sends the select and draws the clear itself as a quad fill (begin 0x4400 with 7, state word `0x8f80a944`). Bit 23's test is the same test that hands the clear to the kernel (ioctl `0x6f64000e`): the kernel-fill flag in context +0x7b70 bit 4, the area not below the threshold at context +0x19dd4, bit 27 of the descriptor clear, a nonzero field in descriptor bits 12:10, the routine's last argument nonzero and conditions on the write masks. Bit 31's test is bit 23's test passing and bit 6 of the same +0x7b70 word set; the last argument is nonzero only when colour is cleared, every depth or stencil buffer the visual has is cleared in the same call (or it has none) and one more context flag (+0xce4) is zero. What bit 23 does on the board is **inferred**: it selects the block-fill form for a begin-0xa primitive (the library pairs the bit with that primitive and removes it when it falls back to quads). What bit 31 does is **unknown**: it fits "the fill also writes the depth and stencil planes with the packet's z", but the streams give no case with depth (these tests have no depth or stencil buffer: 0x0452 is 0xf00000 before every clear). It is not a colour write-disable, nor depth-or-stencil only (**inferred**: the colour enables are 0x0452 bits 23:20, all set at every clear), nor a different buffer (**established**: operands 1, 4 and the tile width are unchanged). Bit 29 is never touched by the clear, so it carries the previous select's; the library keeps it set only while none of the enable bits 0x8017 of context +0x700 and 0x800 of +0x704 is set (**established** for the sender; "destination not read" for the board is **inferred**). Bit 23 elsewhere (the swap sequence sends the select three times and ORs it into the last; the X server's fill sends it after a zero select): role **unknown**.
- **Words the 1280 x 1024 replay leaves unrun. established** as senders and framing, role **unknown** unless stated. All come from the shared start of every stream (the kernel's context restore on the first port, the library's default state on the second): `0x9000bda2` at words 23, 231, 1364, 1693, 2889, 3080 and 3513 (bit 23 clear, field 15; at every site but 231 the 16 words after it parse as commands, the kernel's clip push after `0x31008140`; at 231, after `0x310080a0`, the 16 words are zeros and either reading gives the same state); class-0 `0x0740` with `0x1eb` at 1173, 1648, 2029, 3364, 3756 and `0x0f41` (count 3, three zeros: entries 491 to 493) at 1175, 1650, 2031, 3366, 3758; `0x2400800a` and its siblings (no operands; sent by the kernel's context restore); `0x04b0` (class-0 id 0x0b0, count 1, operand 0 or `0x13c11`, after `0x4570` with `0x1000` or `0x0400104c`) at 1181, 1656, 2037, 3372, 3764; `0x0001083d` at 2779 and 3714 (block 0x03d, operands 0x1000 and 0: the mode-3 post-filter scale 1.0 and bias 0); `0x3cf8` to `0x3cfb` (class-0 ids 0x0f8 to 0x0fb, count 16, sixteen zeros each: the kernel replay's closing markers and the library's four blocks after the raster-position program); `0xc480c426` at 1191 and 1314 (attribute 6, the kernel's template word, opcode 0x26 role **unknown**); `0xc280cc1c` at 1308 (slot 2, opcode 0x1c, three zeros, template word for attribute 4, which no library routine reads); `0xc18093ff` at 2500 (normal slot, opcode 0x3ff, four operands 0, 0, 1.0, 1.0, the first word of the library's lighting set-up, then `0xc180cc19`; opcode 0x3ff has no other sender). Seven words carry a nonzero field in bits 22:16 (`0xc5f2c406`, `0xc598cc08`, `0xc592cc0d`, `0xc596d015`, `0xcec6c406`, `0x305cc02e`, `0x2f64c02e`: field 0x72, 0x18, 0x12, 0x16, 0x46, 0x5c, 0x64; bit 16 is zero in all seven) after the slot select `0x10850` (which follows `0x4570` and `0x04b0`) and before `0x10658` `0x120000`, the order of the kernel's replay of a saved open primitive: a colour index, a colour and the edge flag at 1661 to 1667, 2042 to 2048 and 3798 to 3805. The field is the same in every test at the same offset. The kernel accepts a count-0 word only when it is one of the two edge-flag words with these bits masked off, which says the board's saved words carry the field (**inferred**); what it encodes is **unknown**. The workspace's frame builder ignores all nineteen words and still rebuilds `points`, `lines`, `triangle` and `alpha` exactly: none is needed for a pixel in these tests (**established** for these tests only).

## What the frames rule out together

One position rule (truncation to 1/256), one point rule (floor), one line rule (centre sampling along the major axis, ties to the lower pixel on the minor axis), one triangle, quad and polygon rule (centre sampling), one colour conversion (floor(256 c), limited to 255), the alpha test of block 0x01e and nearest-texel perspective sampling with an exact divide and index 32 wrapped rebuild nine frames. Each alternative in the survey moves at least one frame. Rules the survey lists as matching every frame are those these tests cannot see.

## Rules no stored frame tests

Each of these was looked for in every stream that has a stored frame (`points`, `lines`, `triangle`, `alpha`, `blend`, `checkr3d`, `aapts`, `aalines`).

- Triangle edge ties (a centre exactly on an edge): **not tested**. With positions truncated to 1/256 no pixel centre falls on an edge in `triangle`, `alpha`, `blend` or `checkr3d`: keeping or dropping every edge centre gives the same frames (survey rows "triangle: keep every edge centre" and "drop every edge centre").
- Which neighbour owns a pixel on an edge shared by two triangles: **unknown: no shipped software or published source depends on it.** A patent says each shared subpixel has exactly one owner, decided by consulting the neighbouring pixels of the quad, and does not say which side. No shipped stream or stored frame draws a shared edge with a tie, and a run of any software model shows only the model. Silicon test: with depth test, blending, antialiasing and dithering off and a one-colour 8-bit window, clear the window to black; draw two triangles that share an edge passing exactly through pixel centres, with every vertex on a half-integer window coordinate (rectangle corners at x.5, y.5 split by its diagonal; also one split by a vertical and one by a horizontal edge through centres), each filled by logic-op XOR with a white constant so a pixel drawn twice returns to black and a pixel never drawn stays black. Read the window back with `glReadPixels`. A pixel on the shared edge that is white was drawn once; black means a hole or a double hit, and holes are told from doubles by repeating with ADD blending at 50% grey (grey 128 once, 0 for a hole, 255 for a double). Repeat with the two triangles drawn in the opposite order and with each triangle's vertex order reversed. Which neighbour owns an edge pixel (left against right, top against bottom, and whether it depends on the vertex order) is read off the white pixels of the four runs.
- Whether a line's end pixel is drawn: **not tested** in `lines` (no end on a centre, above).
- Depth: **not tested** (see [Depth](#depth) for what the library shows). `blend` sends depth word 0x020 = 1 with bit 16 of block 0x004 clear, `checkr3d` draws its squares with no depth test and lets each overwrite the last, and the points, lines and triangle tests draw at one depth.
- Dither: **not tested**. Bit 18 of block 0x004 (`GL_DITHER`, [`tokens.md`](tokens.md)) is clear for every drawn primitive of every stream; only the set-up point primitive drawn under 0x42200 has it, and that primitive has no vertex. The flat-colour frames fit floor(256 c + b) for any b from 0 to 0.2.
- Perspective-correct colour: inferred from `blend` only (above).

## Depth

No stored frame tests depth (above), so this section rests on the N32 `libGLcore.so` of 6.5.30m
(addresses from `software/opengl/asm/ODYSSEY/*.s`), the porting guide 007-4271-001 and the patents in
`references/documents/` ([published-sources.md](../../references/documents/published-sources.md)). `odydiags` 6.5.15 names `glDepthFunc`, `glClearDepth` and `glDepthMask` among
its GL entry points but stores no depth-tested frame.

### The depth word

What the library reads back from, and writes to, the depth part of a pixel. The porting guide says
depth is stored in eye space in an internal floating-point format, packed with stencil into four
bytes; a 2002 comp.sys.sgi.graphics post by an SGI engineer says the same of the format. The
library's conversion routines give its layout:

- **The 24-bit depth word**, as the library's reading of the depth plane
  (`__glOdySpanEyeZ24ToFloat` and `__glOdySpanFloatToEyeZ24` below): bits 23:18 are an exponent e
  and bits 17:0 a mantissa m, with an implied leading one and no sign: the value is (1 + m / 2^18) x
  2^(e - 31). Bits 31:24 of the 32-bit word are not part of it (`__glOdySpanEyeZ16ToEyeZ24` clears
  them). The smallest non-zero value is 2^-31 and the largest just below 2^33, with 18 mantissa bits
  at every exponent: a relative step of 2^-18 everywhere. That the board's depth plane holds exactly
  these bits is by inference the library moves the plane by DMA and converts on the host
  (`RenderFunc_ReadbackDepth`, 0x0d9a23a0, calls `__glOdysseyImageMovePixelsDMAtoHost` and then
  `__glOdysseyImageConvertHostImage`), so the bits are what the board's DMA hands over. Two
  further readings support an unconverting DMA, without proving it. The porting guide (sections "Stencil and
  Depth Buffers" and "Buffer Reads and Writes") says the board converts colour between internal and external pixel formats in hardware,
  but that depth and stencil, kept in an internal floating-point format, are slower to read and
  write "due to float conversions", which the library does on the host. Whether the board's DMA
  parameter block has an output format field that selects pass-through is **unknown** from the
  binaries read here; a read of the kernel's backing-store DMA parameter fill (`odsyDMAOp`) would
  settle it. The library's own depth transfers use pixel-size code 1, four bytes a pixel
  ([kernel.md](../../software/kernel/kernel.md), DMA entry layout).
- **What the value means**, **established** from `__glOdyUpdateDepthSpanInfo` (0x0d9a6360) and
  `__glOdySpanEyeZ24ToWindowZ` (0x0d9a6530): the value is 2S x (d - n) / (f - n), where d is the
  distance in front of the eye, n and f are the eye distances the context keeps at +0x165c8 and
  +0x165d0, and 2S = 2^33 - 2^15 = 8589901824 (the constant 0x41fffff800000000). So it is linear in
  eye distance, 0 at n and 2S at f. 2S is the largest value with mantissa 0x3fffe at e = 63, one
  step below the top of the format.
- **A 16-bit depth word**, **established** as the library's reading (`__glOdySpanEyeZ16ToWindowZ`
  and `__glOdySpanEyeZ16ToEyeZ24` below): bits 15:10 the same exponent, bits 9:0 the top ten
  mantissa bits. The conversion routines take it when the board-side image's type is
  `GL_UNSIGNED_SHORT` (`__glOdysseyImageConvertHostImage`, source line around 3507); which windows
  have that type is in [Which windows carry the 16-bit word](#which-windows-carry-the-16-bit-word).
- **The fog scale shares the format**: block 0x01a operand 2 is an IEEE single with 96 taken from
  its exponent and shifted right five places ([tokens.md](tokens.md), block 0x01a), the same packing
  as `__glOdySpanFloatToEyeZ24`. **inferred**: fog is evaluated against the same eye-linear depth.

The conversion routines, all in the Odyssey GL driver image conversion source unit of the N32 library:

- **`__glOdySpanFloatToEyeZ24`** in `builds/6.5.30-media/usr/gfx/arch/IP30ODSY32/libGLcore.so`
  (0x0d9a6d80, 352 bytes), **established**, read in full: encodes a span of floats in [0, 1] as
  depth words for a draw. It multiplies by 2S in double, rounds to single, and keeps the single's
  exponent minus 96 and its top 18 mantissa bits (shift right 5, so the low five bits are truncated,
  not rounded). An exponent below 96 gives 0; an exponent of 160 or more gives 0x0fffffff, all 24
  depth bits set and bits 27:24 as well. The sign bit is ignored. A depth of 1.0 (the value 2S = 8589901824 after the multiply) encodes as 0xfffffe, depth 0.0 as 0, and 0xffffff decodes above 1.0 and clamps to 1.0 on the way back (**established** for the library's encoder and decoder; that the board's depth-clear conversion gives 0xfffffe for a clear of 1.0 is **inferred**, because `__glOdysseyClear` hands the clear depth to the kernel as a single of depth x 2S and the conversion happens on the board). Its caller picks it for an
  orthographic draw, where window depth is already linear in eye distance.
- **`__glOdySpanEyeZ24ToFloat`** in `builds/6.5.30-media/usr/gfx/arch/IP30ODSY32/libGLcore.so`
  (0x0d9a6960, 572 bytes), **established**, read in full: the inverse for a readback: rebuilds the
  single from e + 96 and m, fills the low five mantissa bits with the top five of m, multiplies by
  1/2S (1.1641576591783873e-10) and limits the result to [0, 1].
- **`__glOdySpanEyeZ24ToFloat2`** in `builds/6.5.30-media/usr/gfx/arch/IP30ODSY32/libGLcore.so`
  (0x0d9a6ba0, 468 bytes), **established**, read in full: the same rebuild, adding 0x30000000 (96 <<
  23) to the exponent field instead of building it from bytes, used for depth copies between board
  images.
- **`__glOdySpanEyeZ24ToWindowZ`** in `builds/6.5.30-media/usr/gfx/arch/IP30ODSY32/libGLcore.so`
  (0x0d9a6530, 348 bytes), **established**, read in full: a perspective readback. It turns the
  decoded value back into eye distance, d = n + v (f - n) / 2S (eye z = -d), and applies the
  projection's depth rows kept at +0x165f8 to +0x16610: window z = 0.5 + 0.5 (a z + b) / (c z + d),
  limited to [0, 1], or 1.0 where the w term is zero. The requested depth range does not enter this
  routine.
- **`__glOdySpanWindowZToEyeZ24`** in `builds/6.5.30-media/usr/gfx/arch/IP30ODSY32/libGLcore.so`
  (0x0d9a7120, 348 bytes), **established**, read in full: the inverse for a perspective draw, window
  z to eye z through the same rows, then the encoding of `__glOdySpanFloatToEyeZ24`; window values
  at or past the depth-range ends take the precomputed end values.
- **`__glOdySpanOrthoZToEyeZ24`** in `builds/6.5.30-media/usr/gfx/arch/IP30ODSY32/libGLcore.so`
  (0x0d9a6ee0, 568 bytes), **established**, read in full: the orthographic draw with a depth range:
  scales by 2S / (f - n) after the range offset, limits to [0, 2S] and encodes; with the flag at
  span-info +0x210 set (a degenerate range) every pixel takes the one value at +0x208.
- **`__glOdySpanEyeZ16ToEyeZ24`** in `builds/6.5.30-media/usr/gfx/arch/IP30ODSY32/libGLcore.so`
  (0x0d9a67f0, 360 bytes), **established**, read in full: widens 16-bit depth words to 24-bit ones,
  the exponent unchanged and the eight new low mantissa bits copied from the top eight.
- **`__glOdySpanEyeZ16ToWindowZ`** in `builds/6.5.30-media/usr/gfx/arch/IP30ODSY32/libGLcore.so`
  (0x0d9a6690, 352 bytes), **established**, read in full: the perspective readback of a 16-bit depth
  word, widening the ten mantissa bits to 23 by repetition before the steps of the 24-bit routine.
- **`__glOdyUpdateDepthSpanInfo`** in `builds/6.5.30-media/usr/gfx/arch/IP30ODSY32/libGLcore.so`
  (0x0d9a6360, 464 bytes), **established**, read in full: fills the span record the routines above
  read: the eye-distance pair, -d/c from the projection, the scale 2S / (n - f) (stored as a double
  at +0x200; the routines divide by it), and the encoded values of window 0 and 1 at +0x208 and
  +0x20c, each limited to [0, 2S].

### Which windows carry the 16-bit word

- **`__glOdysseyImageDescribeWindow`** in `builds/6.5.30-media/usr/gfx/arch/IP30ODSY32/libGLcore.so`
  (0x0d989710, 1060 bytes), **established**, read in full: fills a 60-byte description of the
  window's colour buffer (called with 0, record at context +0x11d98) or of its depth buffer (called
  with 1, record at +0x11dd4). It classifies the visual from the context's mode record at context
  +3376: RGBA with component sizes 12/12/12/12 gives code 12, 10/10/10/2 code 11, 8/8/8/8 code 10,
  5/5/5/1 code 8, 4/4/4/4 code 7, 8-bit luminance-alpha code 6, 12-bit luminance code 5, 12-bit
  luminance-alpha code 9, 8-bit luminance code 2, and colour index of 8 or 12 bits codes 16 and 17.
  A jump table (0x0dae8fa0, 18 entries) then sets two small fields, +44 and +48, per code and per
  the mode record's bytes +6, +7 and +9: code 12 gives (3, 1), or (2, 0) when byte +6 is clear;
  codes 9 to 11 give (3, 2), (2, 1) when byte +9 is clear, or (2, 2) when byte +6 is clear; codes
  5 to 8 and 17 give (3, 4), (2, 5) or (2, 3) by bytes +7 and +9; codes 2 and 16 give (2, 4).
- **`__glOdysseyImageCalcXferReadParams`** in `builds/6.5.30-media/usr/gfx/arch/IP30ODSY32/libGLcore.so`
  (0x0d9bf200, 3324 bytes), **established** for its `GL_DEPTH_COMPONENT` branch (source lines 5413
  to 5475), read in full: picks the board-side type of a depth readback from those two fields:
  `GL_UNSIGNED_SHORT` (the 16-bit word) for (1, 2), (1, 3), (2, 0) and (3, 1), `GL_UNSIGNED_INT`
  (the 24-bit word) for (2, 2), (2, 3), (2, 4), (3, 2) and (3, 4), and no readback for any other
  pair.
- So, as the library's reading: a window whose visual is RGBA 12/12/12/12 has the
  16-bit depth word, and every other visual with depth has the 24-bit one. By inference bytes +6
  and +9 of the mode record are the double-buffer and depth flags, since a double-buffered 8-bit
  RGBA visual with byte +9 clear gets no depth readback. Why the 48-bit colour visuals get the
  shorter word is not shown; the reason is **inferred** to be room in the pixel, which a
  2005 comp.sys.sgi.hardware post describes as 8 or 16 bytes holding colour and every auxiliary
  buffer. The porting guide's "packed into one 4-byte value on reads and writes" ("Stencil and
  Depth Buffers") is the host-side format, which the library builds from either width.

### Depth range

- **The eye-distance pair n, f** at context +0x165c8 and +0x165d0, **established** from
  `__glOdysseyUpdateTransform` (0x0d9e2980): the projection analysis writes them from the projection
  alone (falling back to the constants ±2S on some branches); the depth range does not enter. So n
  and f are the frustum's near and far distances.
- **`__glOdysseyValidateDepthRange`** in `builds/6.5.30-media/usr/gfx/arch/IP30ODSY32/libGLcore.so`
  (0x0d9e4b40, 584 bytes), **established** as software behaviour, read in full: it clamps the
  requested window range to [0, 1], turns each end into a normalized eye depth, (d - n) / (f - n)
  for the eye distance d whose default window depth is that end
  (`__glOdysseyWindowToNormalizedEyeZ`, 0x0d9e4890), and hands the pair to the generic
  `__glim_DepthRange`. When the near end lies strictly inside (0, 1) it puts the eye-space plane (0,
  0, s, s n) in clip-plane slot 7 (+0x70 of the record at context +1748) and sets bit 7 of the
  enable word at context +1804; when the far end does, the plane (0, 0, -s, -s f) in slot 6 (+0x60)
  and bit 6, with s = -1 when n < f and +1 otherwise. These keep n <= d <= f. An end at 0 or 1 adds
  no plane.
- **The window-z row**, for its coefficients from `__glOdysseyValidateMatrixComb`
  (0x0d9e2f90, source lines 446 to 477, read in full) with `SetDepthRange` (0x0da9be70, the generic
  depth-range store, read in full) and the context set-up (the context module source line 1680): the
  generic code keeps zScale = D (far - near) and zCenter = D (far + near) at context +1736 and +1740
  for the normalized ends, with D = 0.5 x 0x1ffff800 = (2^29 - 2^11) / 2, so 16 D = 2S / 2. The
  Odyssey routine builds the row that leaves as window z (output code 0x26 in routine 214) with
  slope 16 zScale / ((f - n) / 2) times 0.99999999 and offset 16 zCenter, combining the combined
  matrix's z and w columns with the projection's depth rows at +0x165f8 to +0x16610 so that the
  result is in eye distance. By inference from those coefficients: the transform program hands the
  rasteriser the same eye-linear value the library decodes, 2S (d - n) / (f - n) at the default
  range, with n landing at 2S x 5e-9 and f at 2S x (1 - 5e-9): the factor 0.99999999 pulls both
  planes just inside [0, 2S]. With an interior end the row maps the frustum onto the part of
  [0, 2S] the normalized ends select. With an interior end, geometry beyond the
  frustum's near or far distance would land inside [0, 2S], so the library removes it with the
  planes. At the default range nothing beyond the frustum lands inside [0, 2S], and the library adds
  no plane: the board must drop those fragments itself, by their depth value (below).

- The depth a bitmap or pixel rectangle takes from glRasterPos is computed on the host, not read back from the board. The routine at 0xd9c21b0 (the image-utility module, 6.5.30m) dots the raster position's four floats at context +0x100 to +0x10c with the four floats at context 0x10000 - 27224 and divides by the same dot with the four floats at 0x10000 - 27192 (single precision), adds 5e-7 in double and returns the single; the matrix validator at 0xd9e2f90 stores the first two floats of each row (the stores to -27224, -27220, -27192 and -27188 follow the depth-row and block-16 arithmetic of its lines 446 to 477). By inference, the rows are the depth row and the block-16 row the board divides for vertices, so a raster position gets the depth a vertex at that position would get, in the same eye-linear board units. The board is queried only for the colour, index and texture coordinate of the raster position (`__glOdysseyUpdateRasterPos`, 0xd986d00). The z of the stippled quads that draw a bitmap is this value (`buzz/pixel-paths.md`).

Block 0x051 bit 1 is set when the far end is below the near one ([tokens.md](tokens.md), block
0x051).

### The depth clear

- **The value the library sends**: `__glOdyim_Clear` (0x0d9644d0, 1476 bytes, the clear module, the multiplications at source lines 137, 139 and 159, one per call to `__glOdysseyClear` at 0x0d964aa0) takes the GL clear depth as a single, widens it to a double, multiplies by 2S (the double 0x41fffff800000000) and narrows the product back to a single with a round-to-nearest conversion (`cvt.s.d`) before passing it. So `glClearDepth(1.0)` sends 2S exactly (the single 0x4fffffc0, the same word the field diagnostics' own clear carries) and 0.0 sends 0.
- **The kernel forwards it unchanged**, **established**, `gfP_OdsyClearBuffer` (ioctl 0x6f64000e, `odsy_clip.o`, 0xc60, 2084 bytes, IP30 6.5.30m): the 44-byte request holds the four colour floats and then the depth word (offset 16); the routine contains no floating-point instruction and stores those five words to the command FIFO as they are, the depth word twice, as the z of the two corners after `0x00014400` operand 10 and the state word `0x8f80a92f`. The colour is also unconverted. So the conversion from the single to the board's 24-bit depth word is on the board, not in the library or the kernel; the library's fallback fill (operand 7, state word `0x8f80a944`, corners as x, y, z floats) passes the same single as z.
- **Consequence**: the rectangle's z operand is in the units of the depth word's value (2S at the far plane), not a window fraction, whatever path draws the clear.
- **Unknown**: how the board maps that single onto an exponent of six bits and a mantissa of eighteen: by truncation, as the library's host encoder does, or by rounding. 0, 2S and the other defaults the library and kernel send are exactly representable at 18 bits (2S has 17 fraction bits set), so no shipped caller discriminates. Any clear depth d for which float32(d x 2S) has a set bit below the 18th mantissa bit does (for example 0.3); reading it back through the library's decoder shows which.

### Clipping at the near and far planes

- Published (US 6,259,460, columns on the raster unit): frustum clipping "is effectively performed
  by the recursive subdivision rasterization" in the raster unit, and user clip planes by the sign
  bit of interpolated texture coordinates. **inferred** for this board: there is no geometric
  far-plane clip; fragments beyond the frustum are dropped per pixel. The microcode agrees: every
  vertex routine computes the clip-space z row and passes it on with output code 0x08
  ([`ucode/buzz_routines.md`](../../software/ucode/buzz_routines.md), routine 214), and no routine compares it; the hardware clip-plane
  routine 0 sends plane distances to the output stage like texture coordinates.
- The library replays vertices through its own clipper when w changes sign or falls below a
  threshold ([opengl.md](../../software/opengl/opengl.md) and the vertex workaround routines), so the near side at w = 0
  is not left to the rasteriser.
- Published (US 6,259,460, the raster unit's description of pixels that are computed but not
  written): "dead pixels" are those not written "due to clipping with the near, the far, or one or
  more of the user-clipped planes". So the near and far cut is a per-pixel kill in the raster
  pipeline, the same mechanism as the user planes. **inferred** for this board.
- **inferred**, from the depth-range planes and the window-z row above: at the default range the
  board drops a fragment by its interpolated depth value, below 0 for the near side and above the
  top of the range for the far side. The library places n and f just inside [0, 2S] (the 0.99999999
  factor) and adds no plane, so it relies on that kill; with an interior end it adds planes because
  the kill would then come too late. The depth clear agrees: the simulator stream of the
  `checkr3d` test (`__clog_chk3d`, word 5099 of `retools/tools/odsy/odydiags_frame_check.py --test checkr3d
  --dump`) clears with the IEEE single 0x4fffffc0, which is
  2S, so a cleared pixel holds the far plane's value.
- Where exactly the far kill sits, at 2S, at 2S plus one step (0xffffff, the largest word) or at
  2^33 (where the 6-bit exponent overflows): **unknown: no shipped software or published source
  depends on it**. The three candidates differ by at most two steps of the top binade, (f - n) / 2^18
  of eye distance, and no shipped software reads depth back from that band: the library writes
  nothing above 2S and clears to 2S. Routes tried: the patents (US 6,104,415, 6,259,460 and
  6,417,858), the porting guide 007-4271-001, the white paper, the transform routines 214 to 234
  and the clip-plane routines (output code 0x08 consumes clip z with no compare; routine 0 sends
  plane distances like texture coordinates), the library's conversion, depth-range, window-z,
  clear and soft-clip routines above, the same routines in the 6.5.8 library (same constants), every
  `odydiags` stream (all draw at z = 0 except `checkr3d`, which draws with the depth test off and
  lies inside the frustum), the Internal Support Tools 2.7 OpenGL suite (below), and the
  comp.sys.sgi archives (a 2000 comp.sys.sgi.graphics report of orthographic programs losing their clipping on a
  V8 under 6.5.9 names no plane or value, and its one reply blames the factory install).

### Vertex pre-clip in the library

Release 6.5.30m, N32 `usr/gfx/arch/IP30ODSY32/libGLcore.so`. The question was whether the library, with `GL_SGIX_vertex_preclip` on, clips on the host and, with it off, sends unclipped geometry (a lead from a recollection, [published-sources.md](../../references/documents/published-sources.md) source 15).

- **established.** State, set in the context-creation routine and `__glOdyim_Enable`, `__glOdyim_Disable` and `__glOdyim_Hint`: an enable byte (context +0x19db4, enumerant 0x83ee, **off at context creation**), the hint word (+0x19db8, enumerant 0x83ef, initially GL_DONT_CARE 0x1100) and a class word (+0x19dbc). The environment variable `GL_VERTEX_PRECLIP` set to `DISABLED`, `FASTEST` or `NICEST` replaces the initial enable and hint (any other value prints "legal values are DISABLED, FASTEST, or NICEST"). `__glOdysseyValidateMatrixComb` derives the class: 0 while the enable is off; with it on, 3 for GL_NICEST and 2 for GL_FASTEST or GL_DONT_CARE; a projection with zero in matrix elements 3 and 7 under GL_FASTEST drops the class to 1 (the case that cannot need it). Classes 2 and 3 set bit 4 of context word +0x16988 and bit 0 of the 0x051 block ([tokens.md](tokens.md)).
- The immediate-mode vertex entries (`__glOdyim_IglooVertex2d` to `4sv`, the vertex-entry module) switch on the class: 0 and 1 call the plain senders, 2 the `_smallw` senders, 3 the `_mag` senders, or the `_mag_line0` senders when bit 22 of the word at +0x7b70 is clear (reading that bit as a line-mode flag is by inference). The plain `__glOdyim_Vertex3f` (0xdace840, 32 bytes) stores the word `0x8080cc03` and three floats to the command FIFO and returns, with no test.
- **established.** `__glOdyim_Vertex3f_smallw` (0xdacf440, 124 bytes) and `__glOdyim_Vertex3f_mag` (0xdad06c0, 200 bytes) first transform the vertex by row 3 of the combined matrix at context +0x9588 (the clip-space w row, [ucode/buzz_isa.md](../../software/ucode/buzz_isa.md)). They store that w in the pre-clip record (+0x19d98), and divert the vertex when the product of this w and the previous one in that record is negative (w changed sign); `_smallw` also diverts when |w| is below the record's first float (+0x19d90, **default 0.0625**), `_mag` when the homogeneous window x or y from rows 0 and 1 of the same matrix exceeds |w| times the record's second float (+0x19d94, **default 8192**), which is a window coordinate beyond 8192 pixels from the window origin. Every other vertex is sent with the same four stores as the plain sender. The fifo_words listing of the three routines (`retools/tools/odsy/fifo_words.py`) shows the identical word stream, `0x8080cc03` then three floats, on the pass path and, for the two checked forms, a branch to an indirect jump on the divert path.
- **established.** The divert target is the pointer at +0x19db0, set to `__glOdysseyVertexWARClip` at context creation; the vertex is passed to it with w = 1.0 in the fourth argument. That routine ends the board's primitive, rebuilds the state for the library's own clipper and replays the held vertices and the new one through the immediate-mode entries, so the clipped polygon is sent as clip-space vertices ([libglcore-odyssey-reads.md](../../software/opengl/libglcore-odyssey-reads.md), "Primitive replay for the clip path"). Under class 3 it also loads four extra clip planes at 1/0.9 of the x and y bounds of the volume. The three limits can be overridden through `GL_ODY_VERTEX_PRECLIP_W_LIMIT`, `GL_ODY_VERTEX_PRECLIP_MAG_LIMIT`, `GL_ODY_VERTEX_PRECLIP_LINE0_EPSILON` and `GL_ODY_VERTEX_PRECLIP_LINE0_LIMIT`.
- **established.** Display lists follow the same switch: the replay routine chosen at `__glOdysseyDlistInterpret`'s callers uses `__glOdysseyDlistInterpretPreclip` when bit 4 of +0x16988 is set (classes 2 and 3), so recorded position words reach the guarded entries one by one; with the bit clear the plain replay routine pushes the recorded words to the FIFO without per-vertex tests (**inferred** from the push-loop call in the decompilation). A recorded bounding box that lies inside the guard lets a list skip the per-vertex path (`__glOdysseyIsBboxClippedRange`; **inferred** from its name and two call sites that it tests the box against the guard).
- The exact tests, read from the two senders' listings (`software/opengl/asm/ODYSSEY.IP30.N32_M4.O/ody_vapi_asm_smallw.s` at 0xdacf440 and the magnified-window vertex assembly module at 0xdad06c0, 6.5.30m). Both form clip w as row 3 of the combined matrix dotted with the vertex plus its fourth term (floats at +48 to +60 of the matrix block), keep it in the pre-clip record beside the previous vertex's w, and divert when the product of the two is strictly negative (a compare of the product with its magnitude; a NaN product does not divert by this test). The small-w sender then also diverts when |w| is below the record's first float, a compare that is also true for a NaN; the other sender has no lower bound on |w| and instead diverts when |x_h| (row 0, floats +0 to +12) or |y_h| (row 1, floats +16 to +28) exceeds |w| times the record's second float (also true for a NaN). The previous w is whatever the last guarded vertex stored in that record (+0x19d98); the senders themselves never clear it. A diverted vertex is passed on with w = 1.0.
- **established.** `__glOdyim_Begin` (0xd9c84e0) sends `0x14400` with the GL mode value unchanged for 0 to 9 (a value of 10 or more raises GL_INVALID_ENUM and sends nothing); the board's own image rectangles use 10 ([`words.md`](words.md)). **unknown:** what the board does with a type above 10: no shipped software sends one.
- **Answer.** With the enable off (the default) the library tests nothing and sends the application's coordinates as given. With it on it clips on the host only for vertices that cross w = 0, come close to it (class 2 and 3) or land beyond 8192 pixels (class 3); it does not clip every primitive. The enable and the hint are two controls, and the fast setting still guards w, which differs from the recollection's single fast-or-accurate choice. **inferred:** the 8192 and 1/16 limits are the library's margin for the rasteriser, consistent with a 4K x 4K region plus guard (source 3); no source states the board's limit.
- **established. What turns pre-clip on.** The enable byte (+0x19db4) has these writers in the N32 library and no others: the environment block of the context set-up (stores at 0xd96aab8, 0xd96aaec, 0xd96ae2c and 0xd96ae98), the 0x83ee case of `__glOdyim_Enable` (store at 0xd95785c) and the 0x83ee case of `__glOdyim_Disable` (store at 0xd95dcf0). The hint word (+0x19db8) is stored by `__glOdyim_Hint` (0xd956b88) and by the same environment block (0xd96aaac, 0xd96ae28, 0xd96ae94). The environment block runs once per context. It first writes the byte as 0 and the hint as 0x1100, then looks up `GL_VERTEX_PRECLIP` (string at 0xdae8468, lookup call at 0xd96aac0): unset leaves it off; `DISABLED` clears the byte; `FASTEST` sets it with hint 0x1101; `NICEST` sets it with hint 0x1102; any other value prints the "legal values" message and leaves it off. The class stored at +0x19dbc (0xd96ab28) is 3 for hint 0x1102 and 2 for any other set byte, before `__glOdysseyValidateMatrixComb` refines it. So a normal context starts with pre-clip off. It comes on through the environment variable at context creation or through `glEnable(GL_VERTEX_PRECLIP_SGIX)` at run time, and the hint only picks the class. The extension is in the library's extension string (0xdae8760), so an application can discover it. The text `VERTEX_PRECLIP` occurs in the six `libGLcore.so` builds of the install tree (o32, N32 and 64-bit, for IP30 and IP35) and in no other shipped library, server module or driver module that was searched, so no visual, drawable or server setting writes the byte (**inferred** from that absence; the search was a string search, not a read of every module's context calls).
- **established. The w guard and its compare.** `__glOdyim_Vertex3f_smallw` (0xdacf440) loads the pre-clip record from the pointer in process word 0x1024 (the record is context +0x19d90) and the combined matrix from the pointer in process word 0x1020. It forms w as the dot product of the vertex with the matrix's w row (the madd chain 0xdacf460 to 0xdacf468, matrix offsets +0x30 to +0x3c) and stores it at record +8 (0xdacf470). Two tests follow. First, the product of this w and the previous one (0xdacf46c) must not be negative: `abs.s` of the product (0xdacf474) is compared unordered-or-equal against the product (0xdacf478), and the divert branch at 0xdacf480 is taken when they differ, which is a sign change between consecutive vertices. Second, `c.ult.s` at 0xdacf484 compares |w| with the float at record +0, and the branch at 0xdacf48c diverts when |w| is below it or either side is not a number. That float is 0.0625 (0x3d800000 in the float pool at 0xdaf4b44, loaded at 0xd96ab24 and stored at 0xd96ab34), replaceable by `GL_ODY_VERTEX_PRECLIP_W_LIMIT` (name at 0xdae84f0). The compare is strict on |w|, there is no test of w against zero and no near-plane distance: w = 0.0625 passes, and so does any w of -0.0625 or less whose predecessor was also negative (the sign test sees no change). The begin routine (`__glOdyim_Begin`, 0xd9c84e0) clears the record's previous w to 0.0 on the path that does not go to the line-loop code (store at 0xd9c858c; the line-loop path at 0xd9c85c8 was not read), so the first vertex of such a primitive cannot divert on sign (a zero previous w makes the product zero). The class-3 sender `__glOdyim_Vertex3f_mag` (0xdad06c0) has the same sign test (0xdad06f4 to 0xdad0708) and no |w| floor. It diverts when `c.ult.s` (0xdad0728, 0xdad0750) finds |w| times the record float at +4 below |x| or |y| of the matrix's x and y rows, or unordered. That float is 8192.0 (0x46000000 at 0xdaf4b94), replaceable by `GL_ODY_VERTEX_PRECLIP_MAG_LIMIT` (0xdae8550). The line-mode sender `__glOdyim_Vertex3f_mag_line0` (0xdad2200) adds a second pair of tests (0xdad2280 to 0xdad22a0 and 0xdad22dc to 0xdad22fc) against record floats +0xc, +0x10 and +0x18 that were not decoded. The word at +0x18 holds the 1/128 default (0xdaf4b9c, stored at 0xd96ab94) and the 1/512 default is stored beside it at +0x14 (0xdaf4b98, 0xd96ab98).
- **established. What the library's own clipper compares.** The context set-up stores `__glClipPolygon` (0xda623b0) at context +12148 (`InitFunctionPtrs`, 0xd967900). It reaches the per-plane routine at 0xda61a10 through the polygon-clip body at 0xda62010 (the disassembler shows the per-plane routine inside the preceding symbol), once per enabled plane of the six-entry table at 0xdaed0f0: left (1, 0, 0, 1), right (-1, 0, 0, 1), bottom (0, 1, 0, 1), top (0, -1, 0, 1), near (0, 0, 1, 1) and far (0, 0, -1, 1), read through the table pointer at 0xda62138. For each edge it takes the dot product of the plane and the vertex's clip-space (x, y, z, w); a vertex is inside when 0 <= distance (`c.le.s` against zero at 0xda61b1c for the new vertex and 0xda61b20 for the previous one), and a crossing lands at t = d0 / (d0 - d1). So the clipper has no w epsilon and no near-plane distance; the constant that matters for w is the 0.0625 above, which only decides what reaches the clipper. Which of the six planes a replayed primitive enables, and how they combine with the depth-range planes, was not traced (**unknown**).
- **inferred, with the readings established. Coordinate range evidence.** (1) Context creation sets two context integers, +0xe4c and +0xe50, to 6144 (stores at 0xd96f4fc and 0xd96f500). `__glOdysseyValidateMatrixComb` (0xd9e2f90) subtracts each from a viewport-centre term before folding it into rows 0 and 1 (loads at 0xd9e2f98 and 0xd9e3020, `sub.s` at 0xd9e2fb8 and 0xd9e303c). The generic viewport code of the public sample implementation adds such an adjust to the centre to keep window coordinates in a well-behaved fixed-point range, so the subtraction is read as cancelling that bias (**inferred**), which would make the `_mag` guard a limit of 8192 pixels around the window origin, twice the 4096 extent of the largest drawable. If the cancellation did not happen, the guard would sit 6144 pixels off centre; the library read does not show which, because the centre term's own definition was not traced. (2) Context creation also stores 3840 in +0xe20 and +0xe24 (0xd96f4f4), and the generic get routine returns that pair from the branch chain at 0xda44e0c and 0xda44e24 (read as GL_MAX_VIEWPORT_DIMS, **inferred** from the chain's constants), so the library does not offer a viewport above 3840. (3) The scissor and window clip rectangles are packed as two 12-bit fields per word ([tokens.md](tokens.md)), so every rectangle sent to the board lies in 0 to 4095 and is window-relative; the kernel rejects a frame-buffer request of 4096 or more in either extent ([published-sources.md](../../references/documents/published-sources.md)). (4) US 6,259,460 says the line-equation block evaluates each edge at the four corners of "the largest recursive subdivision region (4K by 4K)", that frustum clipping is "effectively performed by the recursive subdivision rasterization", and that dead pixels are those clipped by the near, far or user planes; it says the parser snaps vertices to a grid and does not give the grid. (5) The registry text of the extension speaks of an "extended rasterizable view volume" and gives no size. (6) The vertex words bound nothing: they carry 32-bit floats or raw 32-bit integers, and no sender read clamps or rejects a position before the store; the library's only limit on position magnitude is the guard above, active only with pre-clip on. The porting guide (007-4271-001) names no coordinate limit and the OpenGL on Silicon Graphics Systems guide (007-2392-003) lists the extension in its tables without a limit. Nothing read gives the board's guard band or the width of its window-relative coordinate.
- **unknown: no shipped software or published source depends on it.** What the board does with a vertex that the guard does not divert but that is wildly out of range (the default), whether it produces the precision artifacts the recollection describes, and what bit 0 of the 0x051 block changes on the board. Routes tried: the sources listed above and the patents (source 3 says frustum clipping is done by the recursive subdivision).
- **Frame-buffer layout seen by software.** **established:** the kernel sizes frame buffers in 16 x 16 pixel tiles ([display.md](../display/README.md)) and the library moves pixels by command-stream transfers whose host-side strides are in bytes ([pixel-paths.md](pixel-paths.md); the texture pitch word is in tiles, **inferred**, [buzz.md](README.md)); the client windows are registers, command entries and the display FIFO. **unknown:** the order of tiles or pixels in board memory (Hilbert, Morton or row-major tiles): nothing read addresses board memory by pixel position.

### The OpenGL test suite on the diagnostics disc

Internal Support Tools 2.7 ships the VPro field diagnostics twice (`octane/odydiags6510` and
`odydiags6515`, product `field_diags_odyssey`), and both carry `usr/tests/otest/`: the run scripts
`run_otest`, `odytest` and `odycmdfile`, a command file, the CRC reader `readcrc` (it reads the
board's Buzz and PB&J colour CRC registers), and five test lists. The lists name the regression
suite's tests by level: `RAS1` includes `polygon_offset`, `SHD1` `clear_depth`, `sk_DepthFuncEq`,
`sk_DepthFuncGt`, `sk_DepthFuncLt`, `sm_diff_z`, `sm_same_z` and the fragment-lighting tests, and
`XFM1` `clip_planes_buzz`, `material`, `normalize`, `one_sided_rgb`, `two_sided_rgb`,
`vertex_light`, `vertex_lights` and `vertex_spot_lights`. **established**: neither package holds
the `otest` program, the test sources or any expected checksum. `run_otest` names the golden CRC
file `fullcrc.ody` and writes it with `-cr`; the package's file list (`field_diags_odyssey.idb`,
211 entries, the same paths in both builds) has no such file and no test directory, and no other
package's file list on the disc installs anything under `usr/tests`. The Customer Diagnostics
disc for the Fuel holds system online tests and `pandora`, whose graphics test writes and compares
pixels; none draws a lit or depth-tested scene. So the suite gives test names, not expected values, for depth, offset and lighting.

### Interpolation

Published (US 6,104,415 and 6,259,460): the raster unit generates perspective-corrected barycentric
coordinates and the shader bilinearly interpolates depth with them. **inferred** for this board:
depth, being linear in eye distance, is interpolated with perspective correction, so each pixel's
depth is its own eye distance.

### Polygon offset

- **`__glOdyim_PolygonOffsetEXT`** in `builds/6.5.30-media/usr/gfx/arch/IP30ODSY32/libGLcore.so`
  (0x0d95f340, 536 bytes), **established**, read in full: builds block 0x058 from the factor and
  bias once, with no per-polygon slope. It finds the eye-space width of the view at the far distance
  f by unprojecting the clip x = +1 and x = -1 points at f's projected depth through the inverse of
  the projection (`__glInvertTransposeMatrix`), divides it by the window width (context +3700) times
  2^-23 times (f - n), and multiplies by tan(L) (context +0x21ef4). The offset is factor x that / 16
  + bias x 2 / 2^-23, limited to [-2^24, 2^24 - 1], truncated, and stored in bits 24:0 of block
  0x058 with bits 31:25 kept. `__glOdysseyUpdateTransform` (0x0d9e2980) calls it again whenever the
  projection changes and either term is non-zero.
- **`__glOdyim_PolygonOffset`** in `builds/6.5.30-media/usr/gfx/arch/IP30ODSY32/libGLcore.so`
  (0x0d95f2e0, 96 bytes), **established**, read in full: the core entry: passes the factor and units
  x 2^-23 (context +0x1fc, set by `SWInit`) to the routine above, so units count as 2 offset steps
  each.
- **The limit angle L**, **established** from `SWInit` (0x0d96a950): 70 degrees, or the value of the
  environment variable `GL_POLYGON_OFFSET_LIMIT_ANGLE` when it parses as a number in [0, 90). The
  library thus replaces OpenGL's per-polygon maximum depth slope by the slope of a surface tilted L
  from the view direction, one pixel wide at the far distance.
- In short: offset = factor x tan(L) x (pixel width at f) x 2^23 / (f - n) / 16 + 2 x units, which
  is factor x tan(L) x (pixel width at f) x 2^19 / (f - n) + 2 x units.
- **The 6.5.8 build** (`__glOdyim_PolygonOffsetEXT` at 0x0da5fb00 in the N32 library of the 6.5.8
  Installation Tools and Overlays disc), **established**, read in full: the same arithmetic with the
  same constants (0.0625, 2.0, -16777216.0 and 16777215.0 at gp -15320 to -15308), the tangent
  kept at context +0x21c40. The encoding did not change between 6.5.8 and 6.5.30m.
- By inference the board adds the offset to the encoded 24-bit word, so an offset counts mantissa
  steps of the depth word, a fixed fraction (2^-19 to 2^-18) of the depth value, and not a fixed
  eye distance. Four readings point the same way and none the other:
  1. The field is a signed 25-bit integer limited to [-2^24, 2^24 - 1], exactly the difference of
     two 24-bit words. Steps of a fixed eye distance would need only [-2^19, 2^19], since 2S is
     about 2^19 of them.
  2. The library's unit is 2^14 of the depth value, (f - n) / 2^19 of eye distance: that is one
     mantissa step at f, the step of the top binade [2^32, 2^33). It counts in the word's own steps
     where the word is coarsest.
  3. The library computes the slope term once, at f. Added to the encoded word, k steps move a
     fragment at eye distance d by about k x 2^-19 x 2S (d - n) / (f - n) of value (between one
     and two times that, by where the value falls in its binade), so its eye offset shrinks
     toward the near plane in proportion to d - n. A pixel's eye width under perspective shrinks
     in proportion to d instead. The two agree only where n is small against d: the encoded
     offset is (d - n) / d x f / (f - n) of tan(L) times the local pixel width, times 1 to 2,
     which is between a half and two at d >= 2n when f >> n, and falls to zero as d approaches
     n. So near the near plane the encoded offset is smaller than the slope term asks. Added as
     a fixed eye distance instead, the far-plane offset would be f / d times too large at
     distance d: a decal at a hundredth of the far distance would sit a hundred pixel-depths in
     front of its surface. This ground favours the encoded word over most of the frustum but
     not near n; the conclusion rests on grounds 1, 2 and 4.
  4. The depth bilerp of US 6,259,460 takes three floating-point inputs and gives one
     floating-point output, so the offset meets a float, and a float's integer bit pattern is the
     natural place to add a count of steps. OpenGL later defines a floating-point depth buffer's
     offset unit the same way, as 2 to the power of the depth's exponent less the mantissa width.
  How a fixed offset behaves under an orthographic projection, where pixel width does not change
  with distance, follows from the same reading (the offset still shrinks toward n) and is not
  separately shown. Routes tried: the routines above in the 6.5.8 and 6.5.30m N32 libraries, the
  library's other callers of block 0x058 (`__glOdysseyRenderBitmap` and the stipple path in
  the bitmap module call the same routine), the transform program (no routine reads block 0x058; it
  reaches the raster unit as a class-1 block), the patents, the porting guide (its "EXT polygon
  offset" entry restates the extension only), the field diagnostics (every stream sends block
  0x058 as 0, offset off) and the Internal
  Support Tools 2.7 OpenGL suite (its `polygon_offset` test ships without a program or checksum,
  below).

## Antialiased coverage

The `aapts` and `aalines` frames (`__clog_aapts` 0x10071b40 and `__clog_aalines` 0x1000b550 in `odydiags`; stored 1280 x 1024 frames `aapts.SUM` and `aalines.SUM`, CRC-32 `1850ba19` and `7d84de2f` in `csumlist`) draw antialiased points and lines on a grey background (0.2, 0.2, 0.2, 1). `retools/tools/odsy/odydiags_aa_fit.py` replays both streams through the transform reading and prints the fit below. The frames are the simulator's output, as for every frame in this file.

**State.** Block 0x004 is `0x23201` for points (bit 0 point smooth, bit 17 blending, bits 9, 12 and 13 not needed here) and `0x23202` for lines (bit 1, line smooth). Block 0x04a carries the line width in its first operand and the point size in its second, both with seven fraction bits (see [Block 0x04a](tokens.md)): `aapts` draws sizes 1 (0x80) and 2 (0x100), `aalines` widths 1, 2 and 3 in three screen quarters. Colours are flat, all components 1 or 0, so a channel with source value 1 stores 51 + 204 a and a channel with source 0 stores 51 (1 - a), with a the coverage.

- **Blend**, **established (vendor simulation)**: source alpha over destination on all four bytes with the source alpha equal to the coverage. A white point stores alpha a^2 + (1 - a), so the alpha byte is the blend of an alpha of a with the destination alpha of 1. For the 69 lit pixels of the size 1 points that sit away from other points the colour byte and the alpha byte give the same coverage to one step under this rule.
- **Coverage depends only on the pixel's area in the primitive**, **inferred (vendor simulation)**: a = G(c), where c is the exact area of the pixel square inside the primitive and G is a single monotone curve shared by points and lines. The primitive is a strip of the line width about the segment, or a square of the point size (not a disc). Reading G from the axis-aligned lines (c = width / 2 - |distance| + 1/2) and applying it unchanged to the other primitives:

| c | G(c) | c | G(c) | c | G(c) | Grade |
| ---: | ---: | ---: | ---: | ---: | ---: | --- |
| 0 | 0.00 | 0.3125 | 0.567 | 0.6875 | 0.726 | inferred (vendor simulation) |
| 0.0625 | 0.181 | 0.375 | 0.608 | 0.75 | 0.753 | inferred (vendor simulation) |
| 0.125 | 0.314 | 0.4375 | 0.644 | 0.8125 | 0.791 | inferred (vendor simulation) |
| 0.1875 | 0.423 | 0.5 | 0.667 | 0.875 | 0.843 | inferred (vendor simulation) |
| 0.25 | 0.504 | 0.5625 | 0.686 | 0.9375 | 0.913 | inferred (vendor simulation) |
| | | 0.625 | 0.706 | 1 | 0.997 | inferred (vendor simulation) |

  G is below 0.04 at c = 0 (a pixel entirely outside the edge stores nothing from 0.03 beyond it), 1.000 from c = 1.03, and 0.104 at c = 0.031. The curve is concave to c = 0.5, nearly flat from 0.4 to 0.75 and steep again to 1, so it is not a power law: a pixel half covered stores 0.667, a quarter covered 0.504. The widths 1, 2 and 3 give the same curve (they collapse to within one step as a function of the edge distance), and so do the two point sizes. A closed form for G is **unknown**; block 0x045, which `diag_lineAA_gamma` (0x1052e1d0) loads with 255 and 0x76ff before both tests, is the only register the streams set that could shape it, and no shipped software reads back what it does ([`words.md`](words.md)).
  Fit quality, edge pixels only (stored coverage strictly between 0 and 1): near-axis lines 4527 pixels, mean difference 0.4 step of 204, largest 4; size 1 points 49 pixels, mean 2.9, largest 8; size 2 points 277 pixels, mean 2.4, largest 8. The line of slope -0.27 (15 degrees from the x axis) has 1367 edge pixels with a mean difference of 7 steps and a largest of 26: the area rule explains why its centre pixels reach only 0.90 (the unit strip leaves the corners of a pixel on its centre line uncovered, exact area 0.90), but the hardware reads about 0.03 higher than G of that area. The residual for oblique lines is **unknown**.
- **Why the rejected readings fail.** The size 1 point's "pi/4 at the centre" is not a disc: the sample points never sit on a pixel centre (offsets 0.06 and 0.13), where the square footprint covers 0.82 of the pixel and G(0.82) = 0.79, the stored 0.784. The "0.15 at 0.95 pixel" is G(0.05): the curve has a fat low tail. The corner point (centre on a pixel corner) lights four pixels at c = 0.25, G = 0.504, the stored 0.49 to 0.50.
- **Line ends**, **unknown**: pixels within 1.5 of an end are not predicted by the strip clipped at the endpoints (mean difference 25 steps over 133 pixels with c from either side partial; extending the strip by half a pixel or more fits better when `odydiags_aa_fit.py` is rerun (mean 1.83 steps over 89 edge pixels against 8.86 unextended; [raster-reference.md](raster-reference.md), "Replay results")). The cap rule is not the strip's own.
- **Polygons**: no stored frame draws antialiased polygons. The library sets block 0x004 bit 2 for `GL_POLYGON_SMOOTH` like bits 0 and 1 ([`tokens.md`](tokens.md)), so the board is asked for them; the coverage rule for polygon edges is **unknown** and the area rule is the natural extension (**inferred**, untested).

## Remaining frames

- `checkr3d.SUM`: fitted without a match (above).
- `blend`: fitted without a match (above).
- `aapts` and `aalines` are fitted in [Antialiased coverage](#antialiased-coverage) above.
