# BUZZ notes

Also searched as: VPro, Odyssey, `odsy`, V6, V8, V10, V12 (the same graphics ASIC in the Octane2, Fuel, Tezro and Onyx 350), BUZZ A.1 and B.1 revisions, the command FIFO, context save and restore, Buzz geometry and raster ASIC, transform and lighting microcode (`buzz_xform.bin`, `buzz_ucode`), `odyssey.a` and `odsy_*.o` kernel objects, `libGLcore` Odyssey driver, `odyssey.so` X module, Octane2 graphics, VPro command words, sequencer registers, host-write fence (`0x0a5a`), drawable-id test, V6/V8/V10/V12 differences.

Companion to `BUZZ.h`. Facts are labelled **established** (read from a binary, with where), **inferred** (a reasoned reading) or **unknown**. Release is IRIX 6.5.30 unless said. "IP35" means the kernel objects under `usr/cpu/sysgen/IP35boot/` (`software/kernel/ip35/`), read from the 6.5.30 Installation Tools and Overlays disc; the IP30 objects are under `software/kernel/ip30/`. A fact about one host does not fill a gap in the other.

## Where to find

Each answer lives in the section linked; this table does not repeat it.

| Question | Where |
|---|---|
| Command word grammar: class, COUNT in bits 13:10, id in bits 9:0, how many operands follow | [BUZZ.h](BUZZ.h) section 1, [section 2](#2-per-vertex-and-attribute-words), [COUNT 8 to 14](#count-8-to-14-in-command-words), [words.md](words.md) |
| A word with an id no software sends: shipped words with bit 23 clear take no operands, with bit 23 set COUNT operands (**inferred**, BUZZ.h section 1); what the board does with an id it does not decode is **unknown** | [questions](../../questions/README.md) |
| Depth word format and rounding | [The depth word](raster.md#the-depth-word), [store format and rounding](raster-reference.md#depth-interpolation-store-format-and-rounding), [numeric-formats.md](numeric-formats.md) |
| Context-save record layout and completion protocol | [section 4](#4-context-save-and-restore-kernel-odsy_ctxswo), [completion word and saved record](#pass-5-completion-word-saved-record-and-the-libglcore-side), [fresh-context.md](fresh-context.md#the-save-record) |
| Host-write fence (word 0x0a5a): layout, interrupt, ordering | [section 14](#14-the-raster-runs-behind-the-cpu-the-queue-and-the-host-write-fence), [completion tag in DMA](../dma/README.md), [block 0x5a](#pass-5-completion-word-saved-record-and-the-libglcore-side) |
| Does the raster run behind the CPU | [section 14](#14-the-raster-runs-behind-the-cpu-the-queue-and-the-host-write-fence), [credits and FIFO depth](../board/interrupts-fifo-reset.md#command-fifo-and-credits) |
| Interrupt sources and their routing | [section 6](#6-interrupt-sources-routing-and-the-handlers-not-covered-earlier), [board interrupts](../board/interrupts-fifo-reset.md) |
| Reset store sequence at attach | [the reset store sequence](#the-reset-store-sequence), [board reset](../board/interrupts-fifo-reset.md) |
| Upper half first for 64-bit FIFO stores | [section 12](#12-byte-order-of-64-bit-stores-to-the-fifo-ports) |
| V6 and V8 against V10 and V12 | [section 13](#13-v6-and-v8-against-v10-and-v12), [board identity](../board/README.md#the-revision-nibble-the-letter-and-the-inventory-name) |
| Display, DMA and board registers (outside the raster) | [board registers](../board/board-registers.md), [FIFO ports and credits](../board/fifo-ports-and-credits.md), [DMA](../dma/README.md), [display](../display/README.md), [PB&J](../pbj/README.md); BUZZ's own: [registers.md](registers.md), [section 8](#8-register-map-pass-7) |
| What the transform microcode does, and what a model must provide | [summary](../../software/ucode/buzz_isa.md#summary), [routine map](../../software/ucode/buzz_routines.md), [transform numbers](numeric-formats.md#2-transform-clip-and-perspective-divide) |

The transform microcode (`buzz_xform.bin`, 96-bit instructions) is the board's transform and lighting stage: the host loads it into instruction RAM through the command FIFO and enters a routine by writing its record number to a sequencer register. **established** ([buzz_isa.md](../../software/ucode/buzz_isa.md#summary)). A model either executes it or reproduces each routine's results; the microcode carries no rendering precision (sub-texel bits, filter weights), which is in [raster-reference.md](raster-reference.md). **inferred** that every drawn vertex passes through it, since the host sends untransformed vertices and the combined matrix ([numeric-formats.md](numeric-formats.md#2-transform-clip-and-perspective-divide)).

## 1. IP35 against IP30: command FIFO set-up, water marks, flow control

### What was compared

IP35 `odyssey.a` members, `kernel.o`, `gfx.o`, `rrm.o`, `gfxs.a` and `gfxstubs.a` are in `root/`. They were disassembled with `retools/tools/odsy/disasm_kernel.py` (`KERNEL_DIR=software/kernel/ip35`) into `software/kernel/ip35/disasm/`. Line counts of the disassembly differ in most members (`odsy_init` 4394 against 5102, `odsy_flow` 285 against 490, `odsy_dvi` empty against 580, `kernel` 31723 against 77588); `odsy`, `odsy_compositor`, `odsy_ddc`, `odsy_denali`, `odsy_diag`, `odsy_hpipe`, `odsy_i2c` and `odsy_intr` are the same length. Only the parts below were read; the rest of the diff is **unknown**.

### Water-mark registers 0x6b0 to 0x6b3 and 0x7b5

- **established.** IP35 `odsyInitCfifo` (`odsy_init.o`) sends the same five doubleword stores in the same order as IP30, with the same values: 0x6b0 = 0, 0x6b1 = 0x100, 0x6b3 = 0x5e50, 0x6b2 = 0x7dc0, 0x7b5 = 1, and 0x7f0 = 0x3b9aca00 after the microcode. The values sit in `.lit8` (IP30 offsets 0x30 to 0x50, IP35 offsets 0x48 to 0x68, byte-identical entries); the 0x6b0 store is built from `li 107; dsll32 4` in both. Source: `.lit8` dump of both `odsy_init.o`, and the `odsyInitCfifo` disassembly of both.
- **established.** These are the only stores to those ids in either set of objects: an eight-byte scan of every non-debug section of every `.o` in `software/kernel/ip30/` and `software/kernel/ip35/` finds the five pairs only in `odsy_init.o` `.lit8`, and the IP35 disassembly has no immediate load of 0x6b0 to 0x6b3 or 0x7b5.
- **established.** The rest of the init sequence is the same: block 0x054 with two operands, 2000 microsecond delay, read of board+0x201594 against `0x003d0046`, header words `0x2e008380`, `0x2600807f`, `0x27008000`, then 2048 groups of six from `buzz_ucode`. The array itself is byte-identical on both hosts ([`ucode/buzz_ucode.md`](../../software/ucode/buzz_ucode.md)).
- **established.** One difference in that routine: the argument passed with the delay call. IP30 loads the address 0xaff00080 (HEART space, also read by IP30's `gfx_flow_flush_my_wg`); IP35 loads a gp-relative value that is not resolved in the object. The effect on timing: **unknown**.
- **conclusion.** The values written to blocks 0x6b0 to 0x6b3 and 0x7b5 do not depend on the host. What those blocks configure is **unknown** from the binaries read here (`BUZZ.h` section 5); a read of the flags handler's tests of the FIFO fill status bits would settle the 0x6b2 and 0x6b3 pair.

### Flow control

Where the code lives. **established.** On IP30 the credit accessors `gfx_flow_credit_*` are in `gfxs.a(gfx_flow.o)` and call `heart_flow_control_enable/disable` in the kernel image. On IP35 the same names are in `gfxs.a(gfx_flow.o)` of the IP35 set and touch registers directly; `odsy_flow.o` holds the interrupt handlers on both. IP35 `odsy_flow.o` additionally carries `gfx_flow_pipe_head`, `gfx_flow_clean_up_other_gfxp` and `odsy_flow_await_returned_credits` (IP30's copies are elsewhere or absent in `odyssey.a`).

| Item | IP30 | IP35 |
|---|---|---|
| Credit count read | HEART doubleword at 0xaff00060 + 8 * tnum, shifted left 3 | doubleword at `.lit8[0]` + 776 + 40 * s, shifted left 3, where s is bit 0 of a byte at offset 1320 of a per-cpu record (derived from the disassembly of `gfx_flow_credit_count_get`) |
| tnum (`gfx_flow_credit_tnum_get`) | record word at +88, plus 24 | constant 17 |
| Total (`credit_total_get`) | record field at +24, shifted left 3 | record field at +16, shifted left 3; `gfx_flow_alloc` stores min(arg >> 3, 256) there and at +20 |
| Bias (`credit_bias_get`) | constant 552 | record field at +24, shifted left 3; `gfx_flow_alloc` stores 68, so 544 |
| Attach | under the credit lock, read-modify-write of HEART register 0xaff00040 (set bit n + 8 and rewrite the two-bit field at bits 2n + 10 and 2n + 11 with n, n being the processor number), then `heart_flow_control_enable` (**established**, `gfx_flow_attach_me`, `gfxs.a(gfx_flow.o)`: a doubleword load and store at 0xaff00040 around `mutex_spinlock` and `mutex_spinunlock`, read with `retools/tools/hostfacts.py`; the bit arithmetic is in `kernel/kernel-flow-control.md`). The register belongs to the host chip, not to the VPro board; its bit layout for this use is in `generated/c/board.h` (`HOST_FLOW_MODE`, offset 0x40 from the host chip's base) | writes 0 to the register at base + 784 + 40 * s, then the record's credit total (field +20) to base + 776 + 40 * s, then the record's word +8 with bit 40 set to base + 768 + 40 * s, then a widget identification word to the address held at record +88 |
| Detach | clears those HEART bits, `heart_flow_control_disable` | not read |
| Credit-flow disable on a stuck pipe (`odsyHiwaterInterrupt` failure path) | `heart_flow_control_disable` | stores 0 to base + 784 + 40 * s (the register attach zeroed first) |

`base` is the `.lit8[0]` constant of `gfx_flow.o`, 0x92000000_01000000, an uncached 64-bit address constant; the object carries no relocation on it.

What the register at +784 is, and what +768 and +776 hold beyond the above, is **inferred** only: +776 behaves as the live credit counter (attach loads the initial total, the count accessor reads it back), +784 as the credit-flow enable (zeroed before attach and on a stuck-pipe timeout) and +768 as a configuration word (a flag at bit 40 is added). The block's real name and layout: **unknown**. That 17 and the layout belong to an IP35 interconnect and not to HEART is **inferred** from the absence of any 0xaff000xx access in the IP35 flow code (disassembly of `gfx_flow.o`, `odsy_flow.o`, `odsy_init.o`).

Board-side registers are the same on both hosts. **established.** `odsyHiwaterInterrupt` and `odsyLowaterInterrupt` write the same board registers with the same values (0x200 to 0x101c in the high-water path and to 0x103c in the low-water path; the 0x1034 and 0x1014 stores of the high-water path carry the same values), keep the same 10-try, 1-microsecond credit wait, set the same flag word bit 9 and arm the same 1500-tick `odsyFifoTimer`. Only board-record offsets move (spinlock 0xb440 against 0xb458, cpu-id word -15456 against -15320). So `BUZZ.h`'s flow-control registers apply to both; the difference is the host-side credit source above.

The host-side threshold in `BUZZ.h` (552 on IP30) is a different number on IP35 (544, from the record). **established** by the disassembly cited above; why the two differ is **unknown**.

## 2. Per-vertex and attribute words

The words below are written to the command FIFO by the immediate-mode entry points (`__glOdylc_*`), the vertex-array senders and the clipped-vertex senders in `libGLcore` (N32 build). Values come from every `lui`/`ori` pair in `software/opengl/asm/ODYSSEY/*.s` whose result has bit 31 set and bit 15 set (script-free search; the function names are the first owners listed per value).

### Layout

**inferred** from the table below and from `ApplyParameterF/I` (the Odyssey GL driver attribute state assembly unit, from 0x0d95c4e0), which builds the word as `0xc080d000 | (slot << 24) | opcode` in a loop (slot starts at 6, opcode at 47, count from the d0 field, both counted up per iteration; slot 10, opcode 53 for the second set):

```
 31 30 29      24 23      16 15 14 13    10 9           0
 +----+---------+----------+-----+--------+-------------+
 | T  |  SLOT   | 0x80     | 1 1 | COUNT  |   OPCODE    |  T=1,0 for slot 0; 1,1 otherwise
 +----+---------+----------+-----+--------+-------------+
```

- Bits 15:0 are laid out like a class-1 word's low half (`BUZZ.h` section 1: count in 13:10, id in 9:0), with bits 15:14 both set where class 1 has 0 and P. **established** for the values; the equivalence is inferred.
- Bits 31:24 name an attribute slot: 0x80 position, 0xc1 normal, 0xc3 texture coordinate, 0xc5 colour or colour index, 0xc6 to 0xc9 and 0xca to 0xcd the slots used by the clipped-vertex senders. **established** as values; reading bits 29:24 as a slot number is **inferred** from the loop above.
- COUNT is the number of operand words that follow. **established** for every immediate-mode sender (Vertex3f sends 0x8080cc03 and three floats).
- The opcode numbers a conversion: low bit 1 means the operands are floats, 0 means integer forms converted by the board (Vertex2i/2s share 0x8080c800, Vertex2d/2f share 0x8080c801). **inferred** from the pairs.

### Opcodes (established as values, in the functions named)

| Opcode | Word (slot 0 base) | Sender | Grade |
|---|---|---|---|
| 0x00, 0x01 | 0x8080c800 / c801 | Vertex2 integer / float | established |
| 0x02, 0x03 | 0x8080cc02 / cc03 | Vertex3 integer / float | established |
| 0x04, 0x05 | 0x8080d004 / d005 | Vertex4 integer / float | established |
| 0x06, 0x07 | 0xc580c406 / c407 | Index integer / float | established |
| 0x08 to 0x0e | 0xc580cc08 to cc0e | Color3 ub, us, ui, b, s, i, float | established |
| 0x0f to 0x15 | 0xc580d00f to d015 | Color4 ub, us, ui, b, s, i, float | established |
| 0x16 to 0x19 | 0xc180cc16 to cc19 | Normal3 b, s, i, float | established |
| 0x1e, 0x1f | 0xc380c41e / c41f | TexCoord1 integer / float | established |
| 0x20, 0x21 | 0xc380c820 / c821 | TexCoord2 integer / float | established |
| 0x22, 0x23 | 0xc380cc22 / cc23 | TexCoord3 integer / float | established |
| 0x24, 0x25 | 0xc380d024 / d025 | TexCoord4 integer / float | established |
| 0x2f to 0x32 | 0xc680d02f, c780d030, c880d031, c980d032 | clipped-vertex senders (`CISendClipped*`, `RGBSendClipped*`), four floats each, slots 6 to 9 | established |
| 0x35 to 0x38 | 0xca80d035, cb80d036, cc80d037, cd80d038 | same senders, slots 10 to 13 | established |

**established** for every row above, re-read in a later pass with `retools/tools/hostfacts.py` on the N32 `libGLcore.so` (IRIX 6.5.30m): each word is the value the sender's `lui`/`ori` pair builds. Vertex2/3/4 and Index, integer and float, in `__glOdyim_Vertex*` and `__glOdyim_Index*`; Color3 and Color4 in the display-list `__glOdylc_Color*` senders (all seven type codes) and the immediate-mode `ub` and float forms; Normal3 `b`, `s`, `i`, float and TexCoord1 to 4 integer and float in `__glOdylc_*`. The four-operand count of the slot 6 to 13 words is the count field of the word itself (0xd02f has bits 13:10 = 4; the low half is `BUZZ_ATTR_SLOT6_LOW_HALF` in `generated/c/buzz.h`); that the operands are floats is **inferred** from the default material values `__glOdysseyInitLighting` sends through them. `CISendClippedFmN`, `CISendClippedBmFmN`, `RGBSendClippedFmN` and `RGBSendClippedBmFmN` (and `__glOdysseyInitLighting`) form the slot 6 to 9 words; the `BmFm` (front and back material) forms also form slots 10 to 13.

Order of the data type codes: unsigned byte, unsigned short, unsigned int, byte, short, int, float (colours); byte, short, int, float (normals). **established** from the opcode to entry-point pairing. Later passes found 0x1c (`0xc280cc1c`, slot 2), 0x26 (`0xc480c426`, the slot 4 default) and 0x33 and 0x34 (`0xd080c433`, `0xd080cc34`, kernel slot 16 words); see [`words.md`](words.md). `generated/c/buzz.h` carries 0x1c, 0x26, 0x33 and 0x34 as `BUZZ_SLOT2_THREE_OPERAND_WORD`, `BUZZ_SLOT4_DEFAULT_WORD`, `BUZZ_SLOT16_ONE_OPERAND_WORD` and `BUZZ_SLOT16_THREE_OPERAND_WORD`. The stored-constant scan in `generated/inventory/tokens.tsv` lists no word with opcode 0x1a, 0x1b, 0x1d or 0x27 to 0x2e, so no shipped code sends them; whether the board accepts them is **unknown: no shipped software or published source depends on it**. **Test that settles it:** rerun the inventory scan (`retools/tools/inventory.py`) when another release's binaries are added.

Other words with the 0x8x or 0x9x form (`0x8e809015`, `0x908091bb`, `0x908091df`, `0x908091ea`, `0x9080bda2`, `0x9080bdc8`, `0x90008116`, `0x90808800`, `0x8f80a944`, `0x8f80b968`, `0xcf80a92f`, `0xd080c433`, `0xd080c439`) have bits 15:14 = 10 (or 11 for `0xd080c4xx`) and are state, program and pixel-transfer words (lighting, clip planes, matrices, `__glOdysseySetProgram`, `ApplyParameter`). Their field meaning: **unknown: no shipped software or published source names the fields.** Test that would settle it: for each id (the low ten bits of the word: 0x015, 0x1bb, 0x1df, 0x1ea, 0x1a2, 0x1c8, 0x116, 0x000, 0x144, 0x168, 0x12f, 0x033, 0x039), find the microcode routine the id reaches ([`ucode/buzz_routines.md`](../../software/ucode/buzz_routines.md), "How a command word reaches a routine"), disassemble it from `software/ucode/disasm`, and list which operand values (source codes 16 to 31, [`ucode/buzz_isa.md`](../../software/ucode/buzz_isa.md)) it reads and the masks and shifts it applies; those bits are the fields. An id the microcode never consumes is handled outside the sequencer, and only a board capture of the FIFO with a known input can name its fields. `0x80000000`, `0xdeadbeef` and `0xbaadcade` in the same list are masks or markers, not words.

## 3. The maximum texture clamp field

Owner: `BUZZ.h` TEXMODE1 to TEXMODE3.

- `__glOdysseyValidateTexture` (0x0d9d26d0, the texture module, source lines 2183 to 2195) builds words 1 to 3 of block 0x016 as follows. For each axis it takes n = max(0, size_level_n - base_level) (object offsets 144, 152 and 148 minus 92 for S, T, R; the S/T/R assignment follows `BUZZ.h`), forms the float 2^n, multiplies by the object's clamp float (offsets 72, 76 and 80, set from `GL_TEXTURE_MAX_CLAMP_S/T/R_SGIX`), converts with `trunc.w.s`, masks with 0x1ffff and ORs it into the context word (offsets 168, 172, 176), keeping the old bits 31:17 (mask 0xfffe0000).
- **established.** The result is not saturated: a product above 0x1ffff wraps through the mask. A size of 2^17 texels reads as 0. Reaching that needs a level of 2^17 or a clamp float of 2^(17-n) or more; the largest texture the driver validates was not checked, so whether the wrap is reachable is **unknown**.
- **established.** The default is 1.0 for all three (`InitTextureObject`, 0x0d9cf5a0, `_lit_3f800000` stored at offsets 72, 76, 80), so the register carries 2^n, the full level size in texels, not size - 1.
- **established.** The TexParameter setters reject a negative value (`c.lt.s` against zero, then `__glSetError`); the float is stored unconverted and the conversion happens in the validate step above.
- **established.** Bits 31:24 and 17 of words 2 and 3 start at 0 (`InitTextureObject`, offsets 172, 176) and this routine only preserves them; bits 23:18 are the wrap auxiliary field written by the wrap setters (see `BUZZ.h`). Word 1 (offset 168) keeps the bits it already holds in 31:17 in the same way. What a nonzero bit 17 or bits 31:24 would do: **unknown**.
- **unknown.** How the board uses the value (clamp coordinate scale, comparison against texel coordinates, interaction with borders). No code in the driver reads it back. Test that would settle it: find the microcode routine that block 0x016 reaches ([`ucode/buzz_routines.md`](../../software/ucode/buzz_routines.md), "How a command word reaches a routine"), disassemble it from `software/ucode/disasm`, and list what it does with bits 16:0 of operand words 1 to 3 ([`ucode/buzz_isa.md`](../../software/ucode/buzz_isa.md), source codes 16 to 31): a multiply or compare against a texel coordinate shows the clamp scale, and a branch on a border flag shows the border interaction. If the microcode only forwards the field, a board capture with a known clamp is the remaining route.

## 4. Context save and restore (kernel, `odsy_ctxsw.o`)

Hosts: IP30 read in full; the IP35 `odsy_ctxsw` is 8 lines longer and was not diffed. **unknown** whether the protocol below is identical on IP35.

### Switch-out: ask the board to save

- **established.** `gf_OdsyPcxSwap` and `gfP_OdsySaveHwShadow` store one doubleword at board PIO base + 0x118000 (the FIFO port is at + 0x110000). In `gf_OdsyPcxSwap(board, outgoing, incoming)` the value is `(7 << 40) | (s << 16) | 1`, where `s` is the slot of the *incoming* context (word 0 of its hardware state) or 127 when there is none; the store is made only when there is an outgoing context. `gfP_OdsySaveHwShadow`, which saves without switching, sends the constant `0x00000700_007f0001` (slot 127, from `.lit8[8]` of `odsy_ctxsw.o`, relocation confirmed). Slot numbers are 7 bits wide: the code uses 127 as "none" and masks with 0x7f. (Pass 5 corrects an earlier reading that the slot was the outgoing one.)
- **established.** Before the store the driver zeroes the word at offset 2300 of the outgoing context's record (the record pointed to at offset 192 of the context's hardware state) and afterwards arms a 1500-tick timeout (`odsy_ctxsw_timeout`) and polls that word, in `gfP_OdsySaveHwShadow` with a 1-microsecond delay loop. A nonzero word cancels the timeout (`untimeout_wait`). On expiry the handler logs "CTXSW timeout" and tests the 4-byte small-data word `odsy_actually_timeout`: nonzero calls `odsy_teardown`, zero arms the same timer again for 1500 ticks. The word is initialised to 1 in `.sdata` of `odsy_ctxsw.o` (IP30 and IP35 builds) and no other member of either `odyssey.a`, nor the IP30 `kernel.o`, `gfx.o` and `rrm.o` or the IP35 `kernel.o`, names the symbol (symbol tables), so nothing in the shipped kernels stores to it and the board is always torn down; only a debugger patch would make it zero. Who writes the word: **inferred** the board (a DMA write into the record), because the driver only clears and reads it.
- **established.** The context's save area is announced to the board before this: the driver sets `kvtophys(record)` and stores its upper 16 bits (masked with 0xffff) at board + 0x4004 and the lower 32 at board + 0x400c (`gf_OdsyPcxSwap`, stores of offsets 16388 and 16396), and keeps both in the board record (-31284 and -31280 from the record base plus 0x10000). **inferred** that these name the DMA target for the save.
- **established.** The caller first detaches other graphics processes from flow control (`gfx_flow_clean_up_other_gfxp`) and checks flow-control attachment; a failed save returns -1.

### Switch-in: select and replay

- **established.** After `odsyMMvalidatePcxSwap` and `gf_OdsyValidateClip` the driver sends class-1 block 0x050 with two operands: `((slot << 12) & 0x7f000) | (some mask & value) | 0xf` and 0, then 0x00014400 (primitive begin) with operand 0, 0x00014001 (primitive end), and four words 0x740, 0x1ed, 0x741, 0, which read as two class-0 writes (bit 16 clear, COUNT 1): id 0x340 = 0x1ed and id 0x341 = 0 (pass 5, below). The choice of slot (`s3`), and the mask from `.lit8[0x10]` = 0xfffffffffff80fff, show that bits 18:12 of the first operand select the context slot and its low nibble is 0xf. What the block does: **inferred** to activate the saved context on the board.
- **Class-0 ids 0x340 and 0x341, and what address 0x1ed reaches.** The pair is an address (0x340) and a data port (0x341): the start-up clear sets the address once to 448 and streams 576 zeros through 0x341, so the port steps its address on each word (**inferred** from that single address word). Which memory the address selects is **unknown**: no shipped software or published source names it. Routes tried: every sender in both kernel builds, N32 libGLcore, `odyssey.so`, the PROMs, both microcode images, the IRIX source tree (its standalone Odyssey code never sends ids 0x340 or 0x341), and the published manuals. Would be settled by a board trace of the geometry engine's use of entries 480 and 491 to 493, or a published description of its local memory. **established** (values and callers) that the kernel is the only sender in the IP30 and IP35 builds: `odsyRestoreGfe` (0x41c4) sends address 491 then three words through id 0x341 (the saved record's word at +172, 0 and 0), so entries 491, 492 and 493 are written in that order; the restart routine (`odsyRestartContext`, 0x4c34) sends address 480 and then the saved primitive word of record +128 after its field arithmetic; `gf_OdsyPcxSwap` sends address 0x1ed and 0 on every context switch-in, which writes entry 493 with the value the restore already gave it; the start-up clear covers entries 448 to 1023. libGLcore (N32), `odyssey.so` and both kernel builds were searched for the words 0x740 and 0x741 formed as constants (the matches are unrelated displacements): none sends them. **inferred**: the memory is not the parameter memory behind register 0x31, whatever the equal address range suggests, because the restart writes entry 480 with a primitive word while parameter word 0x1e0 holds the constant 1.0 that the transform routines read, and the restore writes entries 491 to 493 (0x1eb to 0x1ed) while words 0x1ec and 0x1ed hold the constants 131072.0 and -32.0 that routine 792 reads ([`ucode/buzz_isa.md`](../../software/ucode/buzz_isa.md), constants at 0x1e0 to 0x1ef); and entries 480 and 491 to 493 look like per-context state of the open primitive and of the programmed-I/O pixel transfer, since the word written at 491 is the pixel count the restart tests before it calls `odsyRestorePIOPixel`. Both statements are inferences from who writes them and when. No shipped software reads the memory back. What would settle it: a trace of the board's own use of those entries, or a published description of the geometry engine's local memory.
- **established.** `gf_OdsyPcxSwap` replays state with `odsyRestoreXform`, `odsyRestoreRaster`, `odsyRestoreGfe` and `odsyRestartContext` (all in `odsy_ctxsw.o`, in that order) when the incoming context's hardware-state word at +564 is zero, or when the board's current slot (record +820) is 127 or 0; otherwise it sends only the select sequence. The word is 1 when the context node is created and is cleared by every switch-in, so a context's first switch-in replays only when no other slot is current, and every later one replays. It is not a reset or timeout path: a failed save returns -1 before this point, and a timeout tears the board down. `odsyDownloadUcode` is on the switch-out side: it runs after the save completes, when the outgoing context has a hardware state and a nonzero slot, and rewrites the one microcode record that context's program changed from the kernel's shadow ([fresh-context.md](fresh-context.md#the-kernels-decision-in-gf_odsypcxswap), [partial-command-recovery.md](../../software/kernel/partial-command-recovery.md)).
- **established.** The replay routines write the kernel's shadow back into the FIFO. Class-1 words with visible `lui 1; ori` immediates:
  - `odsyRestoreRaster`, as id/count (ids from bits 9:0, counts from bits 13:10): 018/0 019/0 004/1 005/1 006/1 007/1 015/1 01e/1 01f/1 020/1 022/1 024/1 03f/1 043/1 04c/1 051/1 052/1 056/1 057/1 058/1 258/1 01d/2 03d/2 040/2 041/2 042/2 04a/2 01c/3 021/3 03e/3 048/3 280/3 (the level descriptors, `0x280 + i`) 013/4 017/4 023/4 03a/4 01b/5 053/5 000/6 01a/6 047/6 016/7 030/8 031/8 032/8 033/8 03b/8 04b/8 028/15 029/15 02a/15 02b/15 038/15 04d/15 04e/15 04f/15 200/15 210/15 220/15 230/15 240/15 (the 256-word tables, `BUZZ.h`).
  - `odsyRestoreGfe`: 0x00014400 and 0x00014001 (primitive begin and end).
  - `odsyRestartContext`: 019/0 046/0 000/1 043/1 044/1 258/1 050/2 017/4.
  The list is the set of immediates visible in the disassembly; blocks built with other instructions are not in it. Several coincide with ids in `BUZZ.h` (texture block 0x016, 0x013, 0x01b; settle words 0x043, 0x046, 0x019). Their per-field meaning stays as written there; for the others: **unknown**.
- **established.** `odsyRestoreXform` (about 690 lines), `odsyRestoreVB` (about 1125 lines) and `odsyRestoreVertex` with the `restore*` primitive walkers (`restorePoints`, `restoreLines`, `restoreTriangles`, `restoreTriStrip`, `restoreTriFan`, `restoreQuads`, `restoreQuadStrip`, `restorePolygon`, `restoreRect`) replay transform state and the vertices of an interrupted primitive. Their word formats are in pass 9 below. `odsyResetHwShadow` clears the kernel's shadow of hardware state (not read in detail).

### Pass 5: completion word, saved record and the libGLcore side

**Who writes the completion word.**

- **established.** Offset 2300 of a context record is written by the kernel only as zero, before the save request, and read in the poll loops (`gfP_OdsySaveHwShadow`, `gf_OdsyPcxSwap`; no other store to `2300(` in any IP30 kernel object). No interrupt handler touches it.
- **established.** The record whose physical address goes to +0x4004/+0x400c is the *incoming* context's record (`kvtophys` of the record at offset 192 of the incoming hardware state, `gf_OdsyPcxSwap`), sent after the save completes. The record polled at the next switch-out is that same context's record, now outgoing.
- **inferred.** The board saves into the record last announced through +0x4004/+0x400c, so each context's record receives its own state, and the board writes the nonzero completion word itself, as the last write of the save. Reason: the driver announces exactly that address, never writes the word, and the same board has a host write-back of a 16-bit tag (block 0x5a, below). Not confirmed by hardware. The QEMU model takes this reading: it stores the open-primitive and attribute state into the page, then 1 at offset 2300, once the drawing before the switch is done. **Test that settles it:** zero the word, send the save doubleword with a long draw still queued, and read the word and the record's primitive word (+128) and vertex words together each time the poll sees a change. If the board writes the word last, the record is complete the first time the word is nonzero and the word's value is a constant; if the board writes it first or on its own schedule, a read taken when the word turns nonzero finds the record still stale. Also read the word's value (1 or any nonzero) and whether it is a 32-bit store.

**Block 0x5a, host tag write-back.**

- `__glOdyGetFromHardware` (the state-query module, N32 libGLcore 0x0d985aa0) sends a class-0 word `0x4c0 + n` (n = 0..3 by its argument, COUNT 1) with a sequence number, then `0x00010a5a` with two operands: a halfword index and a 16-bit tag (the incremented counter at context `0x10000 - 22860`). It then polls the halfword at that index in a page the kernel mapped for it (context offsets 27800 and 27964, set from an ioctl in the pixel-map module) until it equals the tag, or a word at offset 124 of another shared buffer until it equals the sequence number.
- **inferred.** Block 0x5a writes its second operand to host memory at the place its first operand names; `odsyDMAOp`'s use (first operand ORed with 0x8000, tag `0x5a00 | n`) is the same block with a kernel target. The 0x8000 bit's meaning: **unknown**. **Test that settles it:** a capture of the board's write-back with the bit set and clear in the same word (the kernel path sets it, the host swap path's operand carries it too), comparing where the data lands and whether a completion tag follows; or a read of the host-side routines that build a block 0x5a operand for another reason to see which paths omit the bit. No shipped read of the board side exists, so the binaries alone give only which callers set it.

**Saved record layout, as the restore code reads it.** **established** as offsets (`odsyRestoreVertex`, `odsyRestoreVB`, the `restore*` walkers in `odsy_ctxsw.o`); the record is the one at offset 192 of the hardware state:

| Offset | Content | Grade |
|---|---|---|
| 140 + 8v | a descriptor word for vertex v (v = 0..3); 2-bit fields at bits 17:16, 15:14 and below select, per attribute, which of four stored entries belongs to the vertex | established |
| 256 + 4v | the position command word of vertex v (an attribute word, `BUZZ.h` section 1), COUNT in bits 13:10 | established |
| 768 + 16v + 4j | its operands, j < COUNT | established |
| 384 + 4k, 1280 + 16k + 4j | first attribute slot: four stored command words (k from descriptor bits 17:16) and their operands | established |
| 400 + 4k, 1344 + 16k + 4j | second attribute slot (k from bits 15:14) | established |
| 2300 | completion word | established |

Re-read with `retools/tools/hostfacts.py` on `odsy_ctxsw.o` and its committed disassembly: **established** for the offsets 140 + 8v, 256 + 4v, 768 (operand base), 384 and 400 with their operand bases 1280 and 1344, and 2300 (stored as zero before the save request and loaded in the poll loops). The 16-byte stride of the operand arrays and the "k from descriptor bits" selection of the stored entry rest on the same full read of `odsyRestoreVertex` and `odsyRestoreVB`; the stride was not isolated again, so treat it as **inferred** from the 1280 and 1344 bases being 64 apart for four entries.

`odsyRestoreVertex` replays the vertex's position word and operands into the FIFO; a word with COUNT 0 must be `0x2f00c02e` or `0x3000c02e` (with bits 22:16 masked) or the kernel logs an error. Before that it calls `odsyRestoreVB` for the attribute slots and, when word 10972 of the structure at hardware-state offset 176 is set, `odsySetProgram` with the program number at 11040 + 4v of that structure. The walkers pick the vertices to replay: `restorePoints` replays none, `restoreLines` one, and `restoreTriStrip` the count n it is given, starting at `(p - n + 4) & 3` for its fourth argument p and stepping modulo 4. **inferred:** the board keeps the last four vertices of the primitive in flight as a ring, and its save writes them with their command words, so that the kernel can resend the vertices a strip or fan still needs. The other slots read by `odsyRestoreVB` after the two above, and `odsyRestoreXform`'s words (it uses sequencer registers 0x20, 0x28, 0x29, 0x31, 0x32, 0x34 and the words `0x8e80xxxx`, `0x9080xxxx`, [`ucode/buzz_isa.md`](../../software/ucode/buzz_isa.md)), were not decoded.

**libGLcore side.**

- `__glOdysseyGetHardwareShadow` (the host-context module) issues ioctl `0x6f64000c` on the device descriptor. By inference from the name that the kernel side is `gfP_OdsySaveHwShadow`; the ioctl switch was not traced.
- **established.** `__glOdyGetFromShadow` calls `__glOdyGetFromHardware` (above) and then `__glOdyDecodeShadowFormat` on a table of 20-byte descriptors (index times 20 from a context pointer at `0x16d24`), which is how glGet reads state that exists only on the board. The descriptor layout is **established** in `opengl/opengl.md` ("The 20-byte shadow descriptors").
- Make-current and lose-current were read in a later pass (`opengl/opengl.md`, make-current and lose-current), and the IP35 `odsy_ctxsw` diff is in section 7 below.

### Pass 9: `odsyRestoreXform` and `odsyRestoreVB`

IRIX 6.5.30m, IP30 `odsy_ctxsw.o`. **established** by reading both routines in full; the store sequences were extracted mechanically from the disassembly (constants folded, loads kept as shadow offsets) and checked by hand. `H` is the context's hardware-state structure (offset 176 of the context passed in), `R` its saved record (offset 192 of the structure). `enc(v)` is `(v & 0x3ff) | ((v >> 10) << 23)`, the way the driver spreads a value over a command word (the same form as the sequencer-register words in [`ucode/buzz_isa.md`](../../software/ucode/buzz_isa.md)). Every store goes to the command FIFO port with a `sync`.

**`odsyRestoreXform`** writes the transform engine's state in this order. The "full" steps run only when the incoming context's slot (word 0 of the structure) is nonzero and differs from the board's current slot (record +820); otherwise only the steps marked "always" run.

1. *Full.* Register 0x31 is a table index and block id 0x1a2 its 16-word data port: for each group start `i` = 0, 16, ..., 496 except 320 and 480 (so 30 groups, 480 words): `0x31008000 | enc(i)`, then `0x9080bda2` (the group at i = 160 sends `0x9000bda2` instead; **established** as values, the data words are the same count), then 16 words from `H + 7356 + 4*i`, then `0x31008000 | enc(H[9888])` (re-selecting the register's saved index). **inferred** that the 512-word table is one 2048-byte block of the saved state and that groups 320-335 and 480-495 are not saved because the board does not hold them.
2. *Full.* Register 0x29 = 410 (`0x2900819a`), register 0x32 = 24 (`0x32008018`), then `0x8e809015` and four words from `H + 9788`: data memory entry 24. Then for entry n = 0..23: `0x32008000 | enc(n)`, `0x8e809015` and four words from `H + 9404 + 16*n`. [`ucode/buzz_isa.md`](../../software/ucode/buzz_isa.md) reads the same sequence in libGLcore as a data-memory load; this confirms register 0x32 is the data address and 410 the load routine's entry.
3. Always: `0x28008000` (register 0x28 = 0), then the program entry list: when the count at `H + 10972` is below 255 the words `0x60008000 | enc(H[9948 + 4*j])` for j < count (a count of 255 or more logs an error and sends SIGKILL to the current process). **inferred** that 0x60 words are the AddProgram routine entry list ([`ucode/buzz_isa.md`](../../software/ucode/buzz_isa.md)).
4. Always: `H[9900]` is cleared and used as the saved index of register 0x34 (`0x34008000 | enc(H[9900])`); register 0x34 is a 68-word table: index 0 and block `0x9080bdc8` with 16 words from `H + 6672`; index 16 and `0x908091df` with 4 words from `H + 6736`. *Full only:* index 36, 16 words from `H + 6752`; index 52, 16 words from `H + 6816`; index 20, 16 words from `H + 6880`. Each block is followed by a reselect of index 0. `H + 6672 + 4*a` is the shadow's word `a` (a = 0..67, contiguous); the board index each later block is sent with is not `a` (the libGLcore senders and this replay agree: shadow position 20 goes to index 36, 36 to 52 and 52 to 20, see [state-sequences.md](state-sequences.md)).
5. Always: the sequencer registers 0x20 + r for r = 0..21 as `((0x20 + r) << 24) | 0x8000 | enc(H[9820 + 4*r])`, skipping r = 6, 11, 13, 15 and 16, and for r = 14 sending `0x2e008380` when the shadow word is zero (the same header word `odsyInitCfifo` opens the microcode load with, `BUZZ.h`).

**`odsyRestoreVB`** (arguments: board, hardware state, a vertex descriptor, one unused word, a count) replays attribute slots from the saved record `R`. A slot is a four-entry array of command words at `R + c` (COUNT in bits 13:10) with, for entry k, its operands at `R + d + 16*k`. The vertex descriptor word 0 (and word 1 for the last two slots) holds a 2-bit entry selector per slot; the routine sends the selected entry's command word and then COUNT operands:

| Descriptor field | Command words `R +` | Operands `R +` |
|---|---|---|
| word 0 bits 17:16 | 384 | 1280 |
| word 0 bits 15:14 | 400 | 1344 |
| word 0 bits 13:12 | 416 | 1408 |
| word 0 bits 11:10 | 432 | 1472 |
| word 0 bits 9:8 | 448 | 1536 |
| word 0 bits 5:4 | 480 | 1664 |
| word 0 bits 3:2 | 496 | 1728 |
| word 0 bits 1:0 | 512 | 1792 |
| word 1 bits 31:30 | 528 | 1856 |
| word 1 bits 29:28 | 544 | 1920 |
| word 0 bits 27:26 | 304 | 960 |
| word 0 bits 25:24 | 320 | 1024 |
| word 0 bits 23:22 | 336 | 1088 |
| word 0 bits 21:20 | 352 | 1152 |
| word 0 bits 19:18 | 368 | 1216 |
| word 0 bits 31:30 | 272 | 832 |
| word 0 bits 29:28 | 288 | 896 |

Re-read with `retools/tools/hostfacts.py` and the committed disassembly of `odsyRestoreVB`: **established** that the routine loads command words at exactly the seventeen offsets in the second column (272 to 544 in steps of 16, skipping 464) and operand words at the third column's offsets, that the selector shifts it applies to the descriptor are 0x1e, 0x1c, 0x1a, 0x18, 0x16, 0x14, 0x12, 0x10, 0xe, 0xc, 0xa, 8, 4, 2 and 0 (each followed by a 2-bit mask), and that the first seven rows (bits 17:16 down to 1:0, minus 9:8) pair each shift with its offset in the order shown. The pairing of the remaining rows (9:8, word 1, and bits 31:30 to 19:18) was not re-followed instruction by instruction; it is **inferred** from the code order matching the table.

Bits 7:6 of word 0 select nothing (no slot 464 is read anywhere). The full replay runs when the context's slot is nonzero and either differs from the board's current slot (record +820) or the count argument is positive; its order is the first twelve rows (bits 17:16 down to 11:10, then 5:4, 3:2, 1:0, word 1 bits 31:30, then 27:26 to 21:20), then the 448 and 544 slots, then the last three rows. Otherwise (slot zero, or already resident with a count of zero or less) only the last three rows (word 0 bits 31:30, 29:28 and 19:18) are replayed. The 448 and 544 slots are also read through a second path. **established** (`odsyRestoreVB`, `odsy_ctxsw.o`, IP30): it is not conditional on anything beyond the full replay itself. It sits between the last of the first twelve rows (word 0 bits 21:20) and the 448 slot, and the only other way in is a jump from that row's error path, so every full replay sends it once. It sends the word `0x908091ea` (bits 15:14 = 10, COUNT bits 13:10 = 4, opcode 0x1ea), then four operands: operand 0 of the selected 448 entry (`R + 1536 + 16*s`, `s` from word 0 bits 9:8), the same word with bit 31 flipped, operand 0 of the selected 544 entry (`R + 1920 + 16*s`, `s` from word 1 bits 29:28), and that word with bit 31 flipped. The partial replay (slot zero or resident) does not send it. **inferred** that it is a board-side pair of values built from the first operand of each of the two slots (the flipped copy being the other half of a pair); what block 0x1ea does with them: **unknown** (`questions/README.md`) (a command-stream trace around a context switch with a known value in the first operand of each slot).

- **unknown** (`questions/README.md`). What the 512-word table behind register 0x31, the 68-word table behind 0x34, data memory entries 0-24 and the seventeen attribute slots hold on the board. On a board it would show in: a dump of the saved record after a save request (`BUZZ.h`, +0x118000) taken together with the command stream that built the state, so that each shadow word can be matched to the stream word that wrote it.

### What is not done

- Where the user context's shadow sits and how libGLcore keeps it (the `libGLcore` side of save and restore, `__glOdysseyMakeCurrent` and the dirty-bit words in the context): not read. **unknown.**
- The per-field layout of the 4165-word textport image replayed by `odsy_tpinit` (`odsy_kern.h`) is not related to this path and was not examined.

## 5. Display timing

See `display/README.md`.

## 6. Interrupt sources, routing and the handlers not covered earlier

Release IRIX 6.5.30m, IP30 kernel objects (`odsy_init.o`, `odsy_intr.o`, `odsy_dma.o`, `odsy_retrace.o`). IP35 was compared in pass 8 (below). Handler order was read from the `.rel.srdata` relocations of `odsy_init.o` (`readelf -r`), the board offsets from the disassembly in `software/kernel/ip30/disasm/`.

### Five interrupt sources

- **established.** `odsyInitIntr` (`odsy_init.o`) allocates five crossbar-widget interrupts with `xtalk_intr_alloc`, reads the vector number of each with `xtalk_intr_vector_get`, and connects them to five handlers with `xtalk_intr_connect`. The handler pointers sit in `.srdata` at offsets 0x30 to 0x50 in this order:

| Source | Handler | Vector kept at board record offset (+0x10000 base) |
|---|---|---|
| 0 | `odsyXtErrorInterrupt` | -19704 |
| 1 | `odsyFlagInterrupt` | -19702 |
| 2 | `odsyDmaInterrupt` | -19700 |
| 3 | `odsyRetraceHandler` | -19698 |
| 4 | `odsySsyncInterrupt` | -19696 |

- **established.** The target address of source 0 is stored at record -19688 and of source 1 at -19680. No address is read for sources 2 to 4.
- **inferred.** Sources 1 to 4 share the one address of source 1 (the board gets one address word for them, below) and the board tells them apart by vector number only. Reason: only two addresses are fetched and only one register pair is written for 1 to 4.

### Which vector serves which source, and how the Bedrock level is chosen

Also searched as: VPro host interrupt, Bedrock interrupt level, INT_PEND bit, five vectors, xtalk_intr_alloc, hub_intr_alloc, interrupt target for the graphics widget.

- **Vector per source. established** (table above; `odsyInitInterrupts`): source 0, the crossbar error (`odsyXtErrorInterrupt`), has its own vector in bits 31:24 of the word at +0x34; sources 1 to 4 take bytes 0 to 3 of +0x1054 in the order flags (`odsyFlagInterrupt`, source 1), DMA (`odsyDmaInterrupt`, 2), retrace (`odsyRetraceHandler`, 3) and soft sync (`odsySsyncInterrupt`, 4). Which board event raises each routed source is in [the handler sections below](#odsydmainterrupt-and-odsyssyncinterrupt) and [../board/interrupts-fifo-reset.md](../board/interrupts-fifo-reset.md).
- **The level is chosen by the host, not by the VPro driver. established** (IRIX 6.5.7 source: `hub_intr_alloc` (the SN Hub I/O layer), `intr_heuristic` and `do_intr_reserve_level` (the SN interrupt code); the five `xtalk_intr_alloc` calls of `odsyInitIntr` are read in the 6.5.30m binary). Each call picks a target processor and reserves an interrupt-pending bit on it; the vector number the driver reads back with `xtalk_intr_vector_get` is that bit, and the address it reads is the hub's pending-bit modify address on the target's node (`xtalk_intr_addr_get`). The target is the processor named by the device description if it is a legal candidate, else a processor on the widget's master node, else the nearest node with one. With no bit requested the allocator takes the lowest free bit of the first pending register of that processor (64 bits a register; interrupts flagged as errors take the second register, bits 64 to 127); bits 1 to 9 of the first register are hard-wired to the hub's own sources, so the dynamic levels start above them. The VPro driver passes no bit, so the five numbers are whatever is free: consecutive on a quiet processor, not fixed across boots (**inferred** from the allocator; no shipped code fixes them).
- **Whether the five land on one processor: unknown** (see [../board/widget-placement.md](../board/widget-placement.md)). The driver programs one destination address for sources 1 to 4 and pins none of them; each allocation re-runs the heuristic.
- **IP30 differs:** the same five calls go to the host chip, whose vectors are HEART status-bit numbers (levels fixed by number range; [../board/widget-placement.md](../board/widget-placement.md)).

### Routing registers (`odsyInitInterrupts`, `odsyDisableInterrupts`)

**established** as stores (offsets from the board PIO base; each word is built in a record copy by read-modify-write and then stored once):

| Offset | Content as written | Grade |
|---|---|---|
| 0x34 | bits 31:24 vector of source 0; bits 23, 22, 21 set; bits 19:16 = `xtalk_intr_target_get` & 0xf; bits 15:0 = bits 47:32 of the source 0 address | established |
| 0x3c | bits 31:0 of the source 0 address | established |
| 0x5c | bit 13 set, bits 12:8 cleared, then bits 12:10 and 7:0 set | established |
| 0x1034 | the interrupt enable mask (`BUZZ.h` flags section) | established |
| 0x103c | `odsyDisableInterrupts` stores 0xffffffff | established |
| 0x1044 | bits 28:25 = the target number (bits 19:16 of the 0x34 word), bit 29 set, bits 24:22, 19 and 18:16 set, bits 15:0 = bits 47:32 of the source 1 address | established |
| 0x104c | bits 31:0 of the source 1 address | established |
| 0x1054 | bits 7:0 vector of source 1, 15:8 source 2, 23:16 source 3, 31:24 source 4 | established |
| 0x105c | interrupt packet header word: three ten-bit groups (bits 9:0, 19:10, 29:20), each a barrier bit (bit 0 of the group, set), a 3-bit destination id (bits 5:3 of the group, 7) and the 4-bit target number (bits 9:6 of the group); the kernel fills the three groups identically (`board/board-registers.md`, 0x105c) | established |

- **established.** `odsyDisableInterrupts` clears bit 21 of the 0x34 word, clears bits 18:16 of the 0x1044 word, then writes 0xffffffff to 0x1034's neighbour 0x103c. (It stores to record offset 4156 = 0x103c.)
- **inferred.** 0x34/0x3c is the error-widget interrupt (vector, target, address of the crossbar error source) and bit 21 of 0x34 its enable; 0x1054 carries the four other sources' vector numbers. 0x103c is a write-one-to-clear counterpart of 0x1034, because `odsyDisableInterrupts` writes all ones to it and `odsyLowaterInterrupt` writes 0x200 to it. Not confirmed by hardware.
- **Answered in pass 12** (section 10): 0x5c is the widget interrupt configuration, 0x1044 and 0x105c the interrupt control and header words, with their fields inferred from the 6.5.30 store values.

### `odsyDmaInterrupt` and `odsySsyncInterrupt`

- **established.** `odsyDmaInterrupt` calls `odsyDMAIrptWakeup`, then increments a per-CPU counter; it reads no board register. `odsyDMAIrptWakeup` takes the board DMA mutex, pops the head of a singly linked list at record offset 28448, clears bit 1 of the entry's word at +8, and when the word is then zero calls `odsyDMADone` and broadcasts the DMA condition variable (record +5816).
- **established.** `odsySsyncInterrupt` calls `odsySwap_softsync_intr`, then `odsyDMAWakeup`, then the same counter increment. `odsySwap_softsync_intr` walks 32 swap slots (bit s of the words at 28568 and 28548) and, for each slot whose condition value read from a host-visible halfword table has reached its limit, calls `odsySwapBuffer`.
- **established.** `odsyDMAWakeup` reads the halfword at the host-mapped page whose address is kept at record +5824; if its high byte is 0x5a it is a block 0x5a tag (`BUZZ_REG_TAG_WRITEBACK`), low byte 0 to 127. It compares the tag with a ring index kept at record +5848 (modulo 128, the 128-entry ring of in-flight DMA ops at record +5856, eight bytes per entry) and retires that many ring entries: for each it clears bit 1 of the op's word at +8, and when that leaves the word zero calls `odsyDMADone`. Counters at record +6880 and +6888 are the retired and issued counts.
- **inferred.** The tag is what `odsyDMAOp` sends with block 0x5a after each op (`0x5a00 | n`, n mod 128), so the board reports completion by writing the tag into the host page, and the Ssync handler is the interrupt that makes the host look at it. The fallback bit-1 list in `odsyDMAIrptWakeup` is for ops that complete by interrupt instead. Not confirmed on hardware.
- **unknown.** Why `odsySsyncInterrupt` runs both swap and DMA retirement, and the meaning of the flag bits other than bit 1 in an op's word at +8.

### `odsyRetraceHandler` and the swap registers

**established** (`odsy_retrace.o`, `odsyRetraceHandler`, `odsySwapBuffer`, `odsyValidateBuffer`, `gf_OdsySchedRetraceEvent`):

- The handler takes the retrace mutex (record +28504), counts the retrace (record +124 and +128), reads the 32-bit word at board +0x10d4 and XORs it with the record copy at +28528 to find the slots whose state changed. For each of the 32 slots with a pending swap (bit in word +28568) it either calls `odsyValidateBuffer`, calls `odsySwapBuffer`, or writes the slot's bit to +0x10b4 after a repeat count. A slot is forced on the run that brings the per-window count to 301 (300 unforced runs) and logged.
- `odsySwapBuffer` writes bit sets to +0x10c4 and +0x10cc (the first word is the bits that go to one state, the second the complement among the same slots), a toggle-like set to +0x10b4, and a word to +0x10bc; each write is followed by `sync`. `odsyRetraceHandler` writes 0 to +0x10bc when a pending word (record +28544) is nonzero and the swap list head (record +28536) is empty.
- After the loop the handler wakes the retrace condition variable (record +28520), calls `rrmValidateRetrace` for each client event queued at record +29864 (`gf_OdsySchedRetraceEvent` adds to that list), `rrmValidateVideoSync` when record +136 is set, and `odsyDMAWakeup`.
- **inferred.** +0x10d4 is a read-back of per-slot buffer-select bits (one bit per double-buffered window or screen slot, 32 slots), +0x10c4 and +0x10cc set and clear those bits, +0x10b4 and +0x10bc are further per-slot bitmaps (the next two bullets narrow them). Reason: every register is written with masks derived from the same 32-bit slot words, and the record keeps an XOR shadow of +0x10d4. The retrace event itself reaching the host as interrupt source 3 is established by the handler table; which board condition raises it (vertical retrace is the handler's name only) is **unknown**. **Test that settles it:** capture the interrupt vector register (+0x1054) and the flag word (+0x1014) at the instant the handler runs, together with the display FIFO's frame boundary, and see which flag bit or condition accompanies source 3; a datasheet for the interrupt source would also do.
- **established** (IP30 `odsy_retrace.o`, `odsySwapBuffer`, `odsyRetraceHandler` and `odsyValidateBuffer` re-read in the committed disassembly; the same code in `driver-functions.md`). Where the five words come from: 0x10b4 gets the windows of one swap whose bit in the buffer shadow (+28528) differs from the wanted-buffer word (+28572); 0x10bc gets the swap-group mask (+28544); 0x10c4 and 0x10cc get the wanted bits and their complement for the windows flagged in +28576. The repeat counts are counted in retrace interrupts: the handler adds one to a window's retry word (record +28620 + 40 x id) once per run, and a swap parked on the fence table (+28548) is forced on the run that brings the per-window count to 301 (300 unforced runs), and re-writes 0x10b4 for an issued swap whose 0x10d4 bit has not changed on the 2nd. `odsySwapBuffer` uses the same word to wait for the other members of a swap group (301 tries, then the window swaps alone). The forced-swap count is cited at `odsySwapBuffer` 0x220 and `odsyRetraceHandler` 0x13a0 (`sltiu` 301, IP30 `odsy_retrace.o`).
- **inferred.** A write to 0x10b4 asks the board to flip the displayed buffer of each named window at the next retrace, and 0x10d4 reads the displayed buffer of each window. Reason: the driver writes 0x10b4 only for windows whose shadow bit differs from the wanted bit, then sets the shadow bit to the wanted bit; the handler counts the swap complete (validates the buffer through `rrmValidateBuffer`, clears the window's pending bit, and broadcasts the sync variable at +28520 that sleeping `gf_OdsySchedSwapBuf` callers wait on) when the XOR of 0x10d4 and the shadow has the window's bit clear. So the board must show the wanted buffer in 0x10d4 after the flip. Whether a second 0x10b4 write for the same window flips again or only repeats the request is **unknown**: the handler re-writes only while 0x10d4 still shows the old buffer, which fits either reading. What raises the retrace interrupt is open as above.
- **software expectation**, from the bodies read. Only `odsyFlagInterrupt` stores to a clear register for its source (the store to 0x101c above); that the other sources need no acknowledge is **inferred**. `odsyDmaInterrupt` and `odsySsyncInterrupt` access no board register, `odsyDMAWakeup` reads only the host tag page, and the retrace handler's board accesses are the load of 0x10d4 and the stores to 0x10b4 and 0x10bc, plus those of `odsySwapBuffer` (0x10b4, 0x10bc, 0x10c4, 0x10cc). The resource-manager routines the handlers call were not searched for board accesses.

## 7. IP35 context switch against IP30 (`odsy_ctxsw.o`)

**established** by a diff of `software/kernel/ip30/disasm/odsy_ctxsw/` and `software/kernel/ip35/disasm/odsy_ctxsw/` (both 6.5.30, the IP35 set from the Installation Tools and Overlays disc), `.lit8` dumps and the jump-and-link target lists of the two objects. The two files have the same function labels in the same order.

- **Same on both.** The save request and the select sequence of section 4: `.lit8` offsets 0x00 (`0xfffffffffffe0fff`, the slot-field mask), 0x08 (`0x00000700007f0001`, the slot-127 save word) and the slot mask `0xfffffffffff80fff` are byte-identical; the board save-address stores at +0x4004/+0x400c, the zeroing of the completion word at record +2300 and its poll, the 1500-tick timeout and the same six uses of +2300 occur in both. So the board-visible protocol is the same on IP35 and IP30.
- **Read-back after the doorbell.** In `gf_OdsyPcxSwap` both hosts follow the 0x118000 store with `sync` and, in the delay slot of the `timeout` call, a doubleword load whose result is not used. IP30 loads from `0xaff00080` (a host-chip register). IP35 loads from the address in `.lit8` offset 0x10, `0x9200000001030100`, an uncached constant in the same 0x92000000_01xxxxxx range as the flow-control block of section 1. **inferred** that this load is a read-back that pushes the posted doorbell out to the board before the timeout is armed; the destination register is not used afterwards.
- **Flow-control credits differ.** IP35 `odsy_ctxsw.o` calls `gfx_flow_credit_count_get` and `gfx_flow_credit_bias_get` before each of six save or switch points and, when the count is below the bias, pins the thread (`rt_pin_thread`), releases the interrupt level, calls `odsy_flow_await_returned_credits(board)`, re-raises the level and unpins. IP30 has none of these calls. After attaching to flow control, IP35 also calls `gfx_flow_attach_me_finish`, and takes the credit target number from a board-record word (record `-19376` from the base plus 0x10000) where IP30 calls `gfx_flow_credit_tnum_get`; the register write is the same (0x1074 with the number in bits 16:12, then 0x107c = 0). **established** as call lists and the code of the attach path. **inferred** that IP35 makes the save wait for credits the board has not returned, because its credit counters are the host-side registers of section 1 and the board could otherwise be switched while a flow-control credit is in flight; IP30's credit state is held in a host chip that the driver does not poll here.
- **Other.** The stack frame of `gf_OdsyPcxSwap` grows from 112 to 144 bytes, which accounts for the local copies of the pinned-thread state. Everything else in the 8 extra lines of the file is addressing differences.
- **Not compared.** The bodies of `odsyRestoreXform`, `odsyRestoreVB` and the other replay routines were diffed only by length (the files differ by 8 lines in 6800) and by the `.lit8` constants above; they are **unknown** to differ beyond what the target lists show.

## 8. Register map (pass 7)

Two kinds of BUZZ register exist: PIO registers the host loads and stores directly in the board window, and command-stream register blocks reached only through the command FIFO. Release IRIX 6.5.30m, IP30 kernel objects unless IP35 is named.

### PIO registers

**established** by a base-register scan of every IP30 kernel object (loads of the PIO base from board record +824, followed through constant offsets; the IP35 scan gives the same offsets and access types). The scan misses accesses through bases passed in as arguments, so the list is complete for constant offsets only. Offsets 0x220000 and up belong to PB&J (`PBJ.h`).

Each offset has its own entry, with the function that reaches it and its derivation, in `board/board-registers.md`; the display-side addresses are in `pbj/README.md`.

- **inferred.** The 0x4000 group holds the context-save engine (0x4004/0x400c) and the performance and diagnostic regions: `odsyInitPfRgn`/`odsyDestroyPfRgn` and `gfP_OdsyPerfStat` are its only users outside reset, and the status0 bits `PERF_STATS_PUSH_ACTV` and `DIAG_HIST_PUSH_ACTV` name such engines. The registers are named, and 0x4044/0x4014 decoded, in section 10.
- **established.** `gf_OdsyMapGfx` hands clients windows at board +0x000000 (2 pages, so these PIO registers up to 0x7fff), +0x100000, +0x110000 (the command FIFO), +0x118000, +0x120000, +0x200000, +0x220000 (8 pages, the PB&J read-back) and +0x400000 (the display FIFO) (`BUZZ.h` section 5). What +0x100000, +0x120000 and +0x200000 hold beyond the one read at +0x201594: **unknown**. **Test that settles it:** list every access to those three windows in the simulator-built diagnostic's command streams (`odydiags`, see the windows section below) and in the X module and kernel; a store pattern or a read that differs from the FIFO port's would name the role.

### Command-stream register blocks

The full set of blocks the board holds as context state is what the kernel replays after a lost context (`odsyRestoreRaster`, `odsy_ctxsw.o`, decompiled with m2c from `software/kernel/ip30/disasm/odsy_ctxsw/`). **established**: each row is a class-1 word the routine sends, its operand count, and the offset in the hardware-shadow record (the structure at offset 0xb0 of the routine's second argument) it reads the operands from, in send order. Settle groups (0x043, 0x046, 0x019) between them are left out.

**Two shadows, one name.** This page and `words.md` write "hardware shadow" and "hardware-shadow offset N" for the 11128-byte structure at context +176 (0xb0). It is the client's own memory, not a board record: `odsyPinAndMapGctxSwShadowRgn` (`odsy_map.o`) pins 11128 bytes at a user address with `useracc`, stores the kernel alias at +176 and the user address at +184, and `gf_OdsyCreateDDRN` zeroes +176 until then (**established**, IP30 disassembly). The kernel replays from it (and writes a few words of it, such as the program-source word at +11060), and the library keeps its working state there (`driver-functions.md` calls it the software shadow). The record the board writes is the separate 16 KB one at context +192 (`kmem_zalloc` in `gf_OdsyCreateDDRN`, template built by `odsyResetHwShadow`, [fresh-context.md](fresh-context.md)): the save area named by +0x4004 and +0x400c. Where a page says only "the hardware shadow", read +176 when it names a replay offset and +192 when it names the save request or the completion word.

| Block | Words | Shadow offset | Known from | Grade |
|---|---|---|---|---|
| 0x017 | 4 | 0x1b24 | | established |
| 0x023 | 4 | 0xe8 | X module and textport send it with the 0x022 sequencer pair (`opengl/opengl.md`) | established |
| 0x052 | 1 | 0xe4 | | established |
| 0x01d | 2 | 0xa8 | | established |
| 0x053 | 5 | 0x1b34 | rectangle copy (`opengl/opengl.md`) | established |
| 0x004, 0x005, 0x022, 0x015, 0x056 | 1 each | 0x84, 0x88, 0xc8, 0x8c, 0x1cb0 | 0x004 raster mode (textport) | established |
| 0x048 | 3 | 0xcc | | established |
| 0x03f | 1 | 0x80 | glyph set-up (textport sends 6) | established |
| 0x04e, 0x04f | 16 each | 0x00, 0x40 | 32 x 32 stipple or glyph bitmap (`BUZZ.h` section 5) | established |
| 0x04a | 2 | 0xdc | | established |
| 0x01b | 5 | 0x138 | texture environment | established |
| 0x016 | 7 | 0x14c | texture modes | established |
| 0x051, 0x04c | 1 each | 0x1b20, 0x1cac | | established |
| 0x021 | 3 | 0xbc | blender: word 0 equation (15:13) and factor codes (12:6, 5:0), words 1 and 2 constant colour ([`raster.md`](raster.md), logic operations) | established |
| 0x030-0x033, 0x03d or 0x03b | 4 x 8, 2 or 8 | 0x1174 | post-filter scale and bias, by the mode word at shadow 0x1170 (1 or other: 0x030-0x033; 3: 0x03d; 2: 0x03b) | established |
| 0x028-0x02b, 0x03a or 0x038 | 4 x 16, 4 or 16 | 0x1070 | a second three-layout set chosen by the word at 0x106c (1 or other: 0x028-0x02b; 3: 0x03a; 2: 0x038) | established |
| 0x01e, 0x01f, 0x020, 0x058 | 1 each | 0xb0, 0xb4, 0xb8, 0xd8 | | established |
| 0x01a | 6 | 0x90 | | established |
| 0x047 | 6 | 0x1b94 | | established |
| 0x013 | 4 | 0x1bac | texture LOD | established |
| 0x03e and the tables | 3, then 0x200-0x24f and 0x280+i | 0x11f4 | texture offset, five tables, level descriptors (`BUZZ.h` section 2) | established |
| 0x006 | 1 | 0x468 | | established |
| 0x018 | 0 | | | established |
| 0x01c | 3 | 0x1a04 | | established |
| 0x057 | 1 | 0x1cb4 | | established |
| 0x04d | 16 | 0xf8 | a third 16-word bitmap beside 0x04e/0x04f | established |
| 0x042 | 2 | 0x1ca4 | | established |
| 0x007 | 1 operand, sent 8 times with indexes 7 down to 0, each followed by block 0x250 plus the index (6 operands) | 0x1bdc plus 24 per index | per-index entry select; see [`words.md`](words.md) | established |
| 0x04b | 8 | 0x2b40 | window descriptor (`opengl/opengl.md`) | established |
| 0x041, 0x024, 0x040 | 2, 1, 2 | 0x2b60, 0x2b68, 0x2b6c | 0x040/0x041 also sent by `odsyClipPush` | established |

- The 0x028-0x02b / 0x03a / 0x038 choice is a new instance of the three-layout pattern of the post-filter blocks: one shadow region (0x1070-0x116f, 64 words) goes out as four 16-word blocks, one 16-word block or one 4-word block. libGLcore sends 0x00013c28-0x00013c2b, 0x0001103a and 0x00013c38 only from the context module (`__glOdysseyValidateHardware`). What these blocks hold: **unknown**; their size (a 4 x 4 matrix per block, or four 16-entry sets) is the only clue. **Test that settles it:** read the values `__glOdysseyValidateHardware` stores into the shadow region at the time it sends them (a matrix would hold the context's transform state, a table would hold a constant set), with the function and the source variable named in the context-module notes.
- **established.** Every block id the kernel replays is below 0x060 apart from the tables (0x200-0x24f), the level descriptors (0x280+) and 0x258 (`0x00010658` with one operand, the last word of the routine). A scan of `lui 1` / `ori` command words in libGLcore, the X module and the kernel finds no class-1 id between 0x060 and 0x1ff that is stored to the FIFO; the libGLcore hits in that range are context offsets, not command words (checked by their use as load and store displacements). So the raster state the board holds as context is the set above. **inferred**, because the scan relies on the immediate form.
- **unknown.** Field layouts of the blocks with no "Known from" entry, and the meaning of the shadow record outside these offsets. Test that would settle it, block by block: take the block id, find the microcode routine it reaches ([`ucode/buzz_routines.md`](../../software/ucode/buzz_routines.md)), and list the operand values and masks the routine applies ([`ucode/buzz_isa.md`](../../software/ucode/buzz_isa.md)); for shadow words outside the listed offsets, find the libGLcore code that stores them (`__glOdysseyValidateHardware`) and match each store to the state setter that dirties it.

### Attribute word defaults (`odsyResetHwShadow`)

**established.** `odsyResetHwShadow` (`odsy_ctxsw.o`) clears 0x900 bytes of the vertex shadow and stores one default attribute word per slot (`BUZZ_ATTR_WORD` layout, `BUZZ.h` section 1). Slot is bits 31:24 (0x80 for position, 0xc0 | slot otherwise); the opcode is bits 9:0; the count bits 13:10.

| Slot | Default word | Opcode | Count | Note | Grade |
|---|---|---|---|---|---|
| 0 (position) | 0x8080c800 | 0x00 | 2 | Vertex2 integer | established |
| 1 | 0xc180cc18 | 0x18 | 3 | a Normal3 form (0x16-0x19 are Normal3) | established |
| 2 | 0xc280cc1c | 0x1c | 3 | | established |
| 3 | 0xc380c41e | 0x1e | 1 | TexCoord1 integer | established |
| 4 | 0xc480c426 | 0x26 | 1 | | established |
| 5 | 0xc580cc0d | 0x0d | 3 | Color3 (0x08-0x0e), the int form | established |
| 6-9 | 0xc680d02f .. 0xc980d032 | 0x2f-0x32 | 4 | the clipped-vertex senders' forms | established |
| 10-13 | 0xca80d035 .. 0xcd80d038 | 0x35-0x38 | 4 | as above | established |
| 14 | 0xce80c406 | 0x06 | 1 | Index | established |
| 16 | 0xd080c433, 0xd080cc34, 0xd080c439, 0xd080cc3a | 0x33, 0x34, 0x39, 0x3a | 1, 3, 1, 3 | four words for one slot | established |

Every default word in the table is **established**: `retools/tools/hostfacts.py` on `odsy_ctxsw.o` shows `odsyResetHwShadow` building each one from a `lui`/`ori` pair. The opcode and count columns are the fields of those words (bits 9:0 and 13:10); the "Note" column readings are **inferred** from the sender families in [`tokens.md`](tokens.md).

The word `0x3000c02e` (sequencer register 0x30 form, [`ucode/buzz_isa.md`](../../software/ucode/buzz_isa.md)) is stored beside them. So opcodes 0x1c (slot 2, three components), 0x26 (slot 4, one component) and the slot-16 family 0x33/0x34/0x39/0x3a exist as board-visible defaults; what attributes slots 2, 4 and 16 carry: **unknown: no shipped software or published source names them**. Section 9, "Attribute ids not sent as constants", gives an inferred reading of slots 2 and 4 from the id layout. Test that would settle it: find every microcode routine that reads source codes 2, 4 and 16 of [`ucode/buzz_isa.md`](../../software/ucode/buzz_isa.md) and follow where its result goes (a colour output, a fog term or an interpolant). (Slot 2 with three components and slot 4 with one are consistent with a secondary colour and a fog coordinate, but nothing names them).

## Interrupts: IP35 comparison and the flags no code tests

Pass 8. **established** by comparing the IP30 and IP35 (`software/kernel/ip35/`) disassembly of `odsyInitIntr`, `odsyInitInterrupts`, `odsyDisableInterrupts` (identical loads, stores, constants and calls once registers are renamed) and of the five handlers plus `odsyRetraceHandler`, `odsySwapBuffer`, `odsyValidateBuffer` and `odsySwap_softsync_intr` (identical after masking the host-record displacements, which move by 24 bytes: for example -19352 against -19328, and the gp-relative loads). Board register offsets, written values, the five-source order, the teardown mask 0x39f02587 and the enable mask building are therefore the same on both hosts. `gf_OdsySchedSwapBuf` differs (53 instruction differences) and was not read: it is a scheduling call, not an interrupt path. The IP35 credit source for the DMA path is the one `section 1` already describes.

**established.** The flags register's bit 12 (named CTXSW_DONE in the driver's own bit table) and bit 26 (unnamed in the table) are never tested by `odsyFlagInterrupt`, are outside the teardown mask, and the other flags readers (`gfP_OdsyDIAGdma` tests bit 11 only, `odsy_flow.o` writes the register without testing named bits) do not test them either. Context-switch completion in software is the host-memory word at record +2300 (section 4), not this bit. So no code in the install gives either bit a use, and nothing says whether the board ever raises them: **unknown** (`questions/README.md`) of the flags register (0x1014) read immediately after a context switch (bit 12) and across a workload (bit 26).

The bit meanings of routing registers 0x34, 0x3c, 0x5c, 0x1044 to 0x105c are inferred in section 10 from the 6.5.30 store values.

## Reset: the fields the binaries cannot settle

Pass 8. The reset row's open items were block 0x054, register 0x7f0 with the ID word, and the water-mark units. **established:** each is written or compared exactly once, by `odsyInitCfifo` on IP30 and IP35 alike (`BUZZ.h` section 5; IP35 comparison in section 1 above). No kernel object reads any of them back, and none of the values (0x003d0046, 0x3b9aca00, 0x5e50, 0x7dc0) occurs as a 32-bit word in `buzz_xform.bin` or in either kernel microcode array (byte search, pass 8), so they do not come from the transform program. The software says nothing more, so each stays **unknown** with its open question in `questions/README.md`:

- **Water marks 0x6b0-0x6b3: unknown.** The values are stored once (above and `BUZZ.h` section 5) and never read back; what the blocks configure is not shown by the binaries. A read of the flags handler's tests of the FIFO fill status bits would settle it.
- **Block 0x054 operands (0, 0x0fffffff): unknown.** 6.5.30 sends 0 and 0x0fffffff (`BUZZ.h` section 5), **established** as values. The two operands look like the bounds of a range. The IRIX 6.5.7 standalone library sends the same block after the FIFO set-up and names it its memory-protect token, with the bottom set above the FIFO's tile area (16 tiles of 16 x 16 pixels at 32 bytes a pixel, 128 KB) and the top set to the board's memory size in bytes, so only the FIFO lies below the bottom: **software expectation** for the role and the operand meaning. No 6.5.30 binary names it, and its 0 and 0x0fffffff leave no region below the bottom, so what 6.5.30 asks of the board is **unknown**. A read of the microcode routine that block 0x054 reaches ([`ucode/buzz_routines.md`](../../software/ucode/buzz_routines.md)) would settle it.
- **Register 0x7f0 = 0x3b9aca00: the sync timeout.** The value is 10^9 in BUZZ clocks. Its role is a **software expectation** from a comment in the IRIX 6.5.7 standalone driver, which sends the same command and names it (section 14), not a measurement of the board; that expiry raises flag bit 1 is **inferred**.
- **ID word 0x003d0046 at +0x201594: unknown** (`questions/README.md`). Tried: both 6.5.30 kernels (one comparison, no other reader); `buzz_xform.bin` and both microcode arrays (no occurrence). **inferred** only that it is an identification or ready word, because the microcode load is skipped when it differs. Next: published `gfxinfo` output and earlier releases' `odsyInitCfifo` binaries (route 1), to date when the check appeared.

## 9. Pass 10: closing the register and command rows

Release IRIX 6.5.30m, IP30 kernel objects and the N32 libGLcore unless named. Each item is **established**, **inferred** or **unknown** with its open question in `questions/README.md`.

### The 0x4000 register group (`odsy_diag.o`)

**established** by reading `odsyInitPfRgn`, `odsyDestroyPfRgn` and `gfP_OdsyPerfStat` (private ioctl 51) in full.

- **Statistics region address, 0x401c and 0x4024.** `odsyInitPfRgn(board, size)` returns at once when a region already exists. Otherwise it allocates a zeroed 16384-byte kernel buffer, keeps `min(size, 16384)` as the region size, pins and maps it for the client, converts the buffer to a physical address and writes bits 47:32 of it to board +0x401c and bits 31:0 to +0x4024, each followed by `sync`. `odsyDestroyPfRgn` frees the buffer and writes zero to both. This is the same high-half and low-half split the shadow region uses at +0x4034 and +0x403c (`kernel/kernel.md`). **inferred** that both pairs are the physical address of a host-memory region the board writes into, from the split and from the pin-and-map step; what the board writes there: **unknown** (`questions/README.md`) (the contents of the region after a draw, taken together with the stream that drew).
- **Statistics control, 0x402c.** The ioctl copies in a 24-byte argument. Word 0 is a request mask: bit 0 create the region, bit 1 write the control register, bit 2 destroy it; a mask with bits 0 and 2 both set is refused with error 22. Creation takes a size from byte 16 of the argument as `(2 << n) * 32` bytes for `n` = that byte (the region is capped at 16384 by `odsyInitPfRgn`), destroys any existing region first, and returns the client's mapping address of the region at offset 8 of the argument. The control word written to +0x402c is built from the same argument bytes: bits 3:0 = byte 16 (low nibble), bit 4 = byte 17 bit 0, bit 5 = byte 18 bit 0, bit 6 = byte 19 bit 0, bit 7 cleared, bits 10:8 = byte 21 (low three bits), plus the fixed bits 31 and 27 (0x88000000; the word's layout is `STATS_CTL` in `generated/c/board.h`). **established** as bit positions. What each field selects on the board: **unknown** (`questions/README.md`) (a read of the status0 `PERF_STATS_PUSH_ACTV` bit and of the region's contents while each control bit is set alone).
- Everything else the group holds (0x4004/0x400c context save, 0x4014/0x4044 master ids, 0x4034/0x403c, 0x404c-0x405c) is covered in section 4 and `kernel/kernel.md`. Section 10 names every register of the group and decodes 0x4014 and 0x4044; the performance and diagnostic mode words' fields remain **unknown** (`questions/README.md`). **Test that settles it:** a list of every store to 0x4014 and 0x4044 across the kernel, X module and libraries with the values written or a diagnostic capture in which another value is written and the board's behaviour differs.

### COUNT 8 to 14 in command words

The comment in [BUZZ.h](BUZZ.h) that calls COUNT 8 to 14 unknown predates this scan; the scan below is the current reading.

**established.** A scan of every `lui 1` / `ori` pair that forms a class-1 command word across libGLcore (all ABIs' decompiled sources), the X module and both kernel sets finds COUNT 8 words only for ids 0x30-0x33, 0x3b and 0x4b, and in each of them the kernel's replay routines send exactly eight operands (`odsyRestoreRaster`, `odsyClipPush`), so COUNT 8 means 8 operands. The pairs with COUNT 9 to 14 in that scan are address offsets used with `addu` or as a load or store displacement (for example `0x201c` in the accumulation code and `0x3420` before a call to `__glOdysseyValidateTexGen`), not words stored to the FIFO. So no class-1 state block with COUNT 9 to 14 is sent.

COUNT 9 to 14 are sent in two other forms, **established** (`tools/command_word_scan.py` over the three libGLcore ABIs and the X module; it finds the attribute words of [tokens.md](tokens.md) and the block-form words below, so it can produce a hit):

- **Block-form words** (bits 15:14 = 10, top byte 0x8f or 0xcf, a slot-15 word of [buzz_routines.md](../../software/ucode/buzz_routines.md)). `0xcf80a92f` (COUNT 10, 23 sites in libGLcore and the X module) and `0x8f80a944` (COUNT 10, 6 sites) are followed by ten operands each, and `0x8f80b968` (COUNT 14, 15 sites) by fourteen (the zoomed pixel move, [pixel-paths.md](pixel-paths.md)); each routine reads exactly that many operands.
- **Pixel-burst lead words**, built at run time as `0x14000 | tag | count << 10` with count `words - words / 16` ([rectangle-write.md](rectangle-write.md)). A row of four-byte pixels whose length leaves a remainder of 9 to 14 pixels sends a lead word with that COUNT and that many data words; the library, the X module and OpenBSD on real boards all do it.

So the board takes COUNT 10 and 14 on the slot-15 words and 9 to 14 on pixel-burst data words: **inferred** as a software expectation, since the shipped code runs on boards with them. Not seen in any form: a state block (class-1 id below 0x60) with COUNT 9 to 14, or a COUNT 11, 12 or 13 on anything but a burst; whether the board accepts those is **unknown: no shipped software depends on it.** The scan cannot see words the code builds from other values; the run-time builders of the attribute family are covered below.

### Attribute ids not sent as constants

**established** that no `lui`/`ori` attribute word in libGLcore (N32, N64 and o32 builds), the X module or the kernel has opcode 0x1a, 0x1b, 0x1d or 0x27 to 0x2e (`tools/command_word_scan.py` lists every id it finds and every id it does not; 0x1a, 0x1b, 0x1c, 0x1d, 0x26 to 0x2e, 0x33, 0x34, 0x39 and 0x3a are absent from the libraries' immediates). The kernel's `odsyResetHwShadow` builds 0x1c, 0x26, 0x33, 0x34, 0x39 and 0x3a as the defaults in section 8. The only run-time builder of attribute words in libGLcore is the material-parameter routine: it forms `0xc080d000 | id | slot << 24` (8 sites, four in the N32 build and four in the N64 build) with ids 0x2f to 0x32 for slots 6 to 9 and 0x35 to 0x38 for slots 10 to 13, so it never produces the missing ids either. A display list replays words it recorded and the vertex-array routines use the same immediates, so neither adds an id.

What would need these ids is absent from the library: the Odyssey build has no `glSecondaryColor` or `glFogCoord` entry point (no such string in the library), and its `glMultiTexCoord*SGIS`, `glBinormal3*SGIX` and `glTangent3*SGIX` entry points are bare `jr ra; nop` stubs (for example `glMultiTexCoord2fSGIS`, `glBinormal3fSGIX`). So no GL call in the shipped library can send them: **established** as a negative result for the shipped software.

**inferred** from the layout of the id space: the ids come in contiguous runs per attribute class (Vertex 0x00 to 0x05, Index 0x06 and 0x07, Color3 0x08 to 0x0e, Color4 0x0f to 0x15, Normal3 0x16 to 0x19 in the order byte, short, int, float, TexCoord 0x1e to 0x25), and each default lies at the same place in its run: Normal3's 0x18 is the third of four (int), Color3's 0x0d the sixth of seven (int), TexCoord's slot-3 default 0x1e the first of eight (one component, int). The gaps hold the other defaults: slot 2's 0x1c is the third of the four ids 0x1a to 0x1d (three components, the int form if they follow Normal3's order), and slot 4's 0x26 (one component) begins the nine ids 0x26 to 0x2e, which with 0x26 as a one-component integer form match a second set of TexCoord forms. On that reading slot 2 is a three-component attribute with byte, short, int and float forms, and slot 4 a second texture-coordinate set. The names of the two slots, and that ids 0x1a, 0x1b, 0x1d and 0x27 to 0x2e are their forms, are **inferred** only; the board's behaviour on them is **unknown: no shipped software depends on it.**

### The 0x220 and 0x230 tables

**established** that no libGLcore store targets context offset 0x7fe4 or 0x83e4 by constant displacement. The only stores at displacements near 0x7fe4 are the level-descriptor writes below, which end at context offset 32740 (the descriptors cover 31968 to 32735). The 0x220 table is therefore a second table with no writer in libGLcore, like the 0x230 table (`BUZZ.h` section 2). **unknown** (`questions/README.md`): the content of both tables on a running board (a dump of the saved record after a save, `BUZZ.h` +0x118000) while a texture-heavy scene runs, to see whether either ever differs from zero.

### Level descriptor words (blocks 0x280 + i)

**established** by reading `__glOdysseyTextureActivate` (the Odyssey GL driver texture assembly unit, source lines 1976-2005), which writes three 32-bit words per level into the context at 12-byte stride (`GC_HW_TEXLEVEL`, `glcore_odsy.h`), ending at context offset 32736:

| Word | Fields written |
|---|---|
| 0 | bits 28:0 from a per-level value of the texture object (object offset 1300 + 4 x level); bits 31:29 kept |
| 1 | bits 11:0 from the level's width in 16-texel units, `(w + 15) >> 4`, rounded up to even (when that value is 4096 the field is cleared and bit 0 is set instead); bits 25:20 from a per-level field at offset 1364 of the texture object's 68-byte per-level record; bits 31:30 from the field at offset 1368 of the same record; other bits kept |
| 2 | not written by this routine |

The rounding to an even tile count and the 16-texel unit are **established** as arithmetic; that word 0 is a board-memory address of the level (the object's per-level value comes from a memory-object reference opened just before) and that word 1 holds a pitch in tiles are **inferred**. The record fields behind bits 25:20 and 31:30 are **established** from `AllocateGfxMemForTexture` (the Odyssey GL driver texture assembly unit, N32 0x0d9d03b0-0x0d9d089f), which fills the per-level record (`opengl/opengl.md`, texture level records): record offset 0 (bits 25:20) is the texel format index that `ChooseSuitableBuzzTexObjFormat` returns (`BUZZ.h` section 3, 0 to 49, so six bits hold it), and record offset 4 (bits 31:30) is the storage class `CalcTexelSizes` returns (0, 1 or 2, the `c` of the allocation's element size `2 << c`). **established** that word 2 has no writer in libGLcore: the only constant-displacement accesses to the level descriptors (`__glOdysseyTextureActivate`, the Odyssey GL driver texture assembly unit 0x0d9d1f90-0x0d9d2537, the stores at 31968 and 31972; and the loads at 31968-31988 in the Odyssey GL driver context assembly unit that send them) store words 0 and 1 and only load word 2. So word 2 is sent as whatever the context holds at that place. What the board does with each field: **unknown**. On a board it would show in the block 0x280 + i operands, matched with the rendered result, for one texture of each storage class.

### The windows at board +0x100000, +0x120000 and +0x200000

**inferred** for +0x100000: it takes command words like the FIFO port at +0x110000. The command streams that the field diagnostics recorded from the board's C simulator (`odydiags` 6.5.15, `__clog_pts` and its siblings) send 3114 of their writes there and 2748 to the FIFO port, the same sequencer words, matrix stores and primitives to both, through `_odsy_diag_wr_hw` and `remap_ody`, which map board +0x100000 to offset 0 and +0x110000 to offset 0x10000 of the diagnostic mapping ([`ucode/buzz_isa.md`](../../software/ucode/buzz_isa.md), pass 18). That the simulator log reflects how a board accepts them is the inference. +0x120000 and +0x200000: **unknown** (`questions/README.md`). The mapping table is in `BUZZ.h` section 5. The only established access is the kernel's read at +0x201594. On a board it would show in: a bus trace of a libGLcore client's accesses into its mapping, or a read of the first words of each window on a quiescent board.

### Where `gf_OdsyMapGfx` places each window in a client's mapping

**established** by reading the routine in full in the 6.5.30m IP30 build, the IP35 build and patch 4103. All three cut the client's address down to a 16 KB boundary and map the windows one call at a time with `v_mapkvsegment`, 16 KB pages, at the offsets below from that address (user offset, board offset from the register base, pages, cache-algorithm argument 0 or 2; the last argument of every call is the client's own address, the faulting address of the request):

| User offset | Board offset | Pages | Cache algorithm, 6.5.30m IP30 and IP35 | Cache algorithm, patch 4103 | Grade |
|---|---|---|---|---|---|
| +0x0000 | +0x100000 | 1 | 0 | 0 | established |
| +0x4000 | +0x120000 | 1 | 2 | 2 | established |
| +0x8000 | +0x000000 (PIO registers up to 0x7fff) | 2 | 2 | 2 | established |
| +0x10000 | +0x110000 (command FIFO) | 1 | 0 | 2 | established |
| +0x14000 | +0x118000 | 1 | 2 | 0 | established |
| +0x18000 | +0x200000 | 1 | 2 | 2 | established |
| +0x1c000 | +0x220000 (PB&J read-back) | 8 | 2 | 2 | established |
| +0x3c000 | +0x400000 (display FIFO) | 1 | 2 | 2 | established |

Every build maps the first two windows for every client and the other six only for a client whose flag word has bit 5 set. The windows end at +0x40000 of the client's mapping, and the +0x1c000 window's eight pages reach exactly to the display FIFO's page. Which cache attribute 0 and 2 request on the board's windows is **unknown** (`questions/README.md`; **Test that settles it:** the host crossbar bridge's or processor's published attribute encoding for the request, which names what the two numbers mean for the host mapping, not what the board does); it is the one field in which patch 4103 differs from the later builds, with the values swapped between the command-FIFO window and the +0x118000 window (the context-switch request page, section 4).

The performance mode word at +0x402c is built identically in the patch 4103 `gfP_OdsyPerfStat` (private ioctl 51): the same 24-byte argument, bits 3:0 from byte 16, bits 4, 5 and 6 from bit 0 of bytes 17, 18 and 19, bits 10:8 from the low three bits of byte 21, and the constant 0x88000000; the word is also kept in the board record (+10444 there) before the register store. The statistics buffer is `(2 << n) * 32` bytes for `n` = byte 16, as in the 6.5.30m routine, and a mask with bits 0 and 2 both set is refused with 22 (**established**, the field positions in the section above).

### Why an attach or map call fails with ENOMEM

**Established** (`gf_OdsyAttach` in `odsy_attach.o`, IP30 and IP35 6.5.30m; [driver-functions.md](../../software/kernel/driver-functions.md)). The call refuses a user address whose low 14 bits are not clear with 22. Otherwise it offers the mapping to `gfxdd_recycle`, and if that does not take it, asks the host's generic `gfxdd_mmap` for a 32 KB extent (256 KB when the client's flag word has bit 2 or bit 5 set). Any non-zero result logs "odsy: cannot attach (ENOMEM)" and returns 12, whatever the cause. Nothing on this path draws on the board's memory manager (`odsy_mm`), so the error is not pool or board-memory exhaustion: it reports that the host could not map the board's window at the address given. `gf_OdsyMapGfx` returns -1 when its `v_mapkvsegment` calls fail, so a client sees its `mmap` of the rendering aperture fail. Which fault inside the host's mapping code a given machine hits (for example a widget window address with no valid physical mapping) is **unknown** here: that code is the host's generic memory manager, outside the VPro objects.

### What stays unknown in the register and command rows

Field layouts of the replayed blocks with no entry in the "Known from" column of section 8, the meanings of blocks 0x019, 0x043 and 0x046, the 0x8e and 0x90 state words, and the water marks are all values the code only stores. The software never reads the board back for them, so each is an open question (`questions/README.md`): the first needs the operands of each block taken from a stream whose GL state is known, one state at a time; the others are named in the reset section above.

## 10. Pass 12: the reset store sequence

The roles below are read from the order and values of the stores in `odsyReset` and `odsyInitInterrupts` (`kernel/kernel.md`) in the 6.5.30 builds and from how the flags and interrupt handlers use each register. A role is **established** where a handler tests or the print table names it, and **inferred** where only the order and value of a store support it.

### The reset store sequence

`odsyReset` in both 6.5.30 builds zeroes the same registers in the same order:

| Offset | Role | Evidence |
|---|---|---|
| 0x1014 / 0x101c | flags, "set privileged" and "clear privileged" forms | 6.5.30 writes 0x101c = 0xffffffff; the set and clear naming of the pair is inferred from that |
| 0x1034 / 0x103c | flag interrupt enable, set and clear forms | 6.5.30 writes 0x103c = 0xffffffff |
| 0x1044, 0x104c | interrupt control, high and low words (the shared target address of sources 1-4 plus enables) | the zero stores are **established** (`odsyReset` in `odsy_init.o`, IP30, re-read with `hostfacts.py` 2026-11-10); the high and low naming, the shared target address and the enables are **inferred** from the order and the address split, with no read-back and no field decode |
| 0x1054 | interrupt vector numbers | the zero store is **established** (same re-read); the vector-number role and its field order below are **inferred** from the order |
| 0x105c | interrupt header (per-source destination widget, transaction number, barrier) | the zero store is **established** (same re-read); the per-source destination widget, transaction number and barrier fields are **inferred** from the order and the three copies of the target in `odsyInitInterrupts`, which this re-read did not cover |
| 0x1074, 0x107c | flow-control configuration, flow-control detach | order; `BUZZ.h` already had both |
| 0x1084 | flow-control clear | order in `odsyReset` |
| 0x108c, 0x109c, 0x10a4, 0x10ac | scan configuration, scan address high, scan address low, scan go | order (four in both) |
| 0x401c, 0x4024, 0x402c | performance-statistics region address high and low, and mode | order; matches section 9's reading of 0x401c/0x4024/0x402c |
| 0x4034, 0x403c | software-sync write-back region address, bits 47:32 and 31:0 | **established** (`gf_OdsyStart` in `odsy_init.o`, IP30, re-read with `hostfacts.py` and the disassembly 2026-11-10): `kvtophys` of the pointer at board record +880 is stored with `dsrl32` and `andi 0xffff` to 0x4034 (bits 47:32) and its low 32 bits to 0x403c; the reset zero stores are also established. That the region is a software-sync write-back target is **inferred** from the registers' position in the reset sequence |
| 0x4044 | software-sync mode | the stores are **established** (`odsyReset`, `odsy_init.o` IP30, disassembly of the 0x4044 store 2026-11-10): bits 7:4 from the master id (record byte 792 and 0xf), bit 16 set, bits 15:14 set with bits 13:8 cleared, bits 3:2 set, bits above 16 cleared; the role as the software-sync mode is **inferred** |
| 0x4014 | glGet write-back offset | the stores are **established** (same disassembly): bits 23:20 from the master id, the low 16 bits forced to 0x12, bit 18 and bit 24 set, bits 19:16 otherwise cleared; the role as the glGet write-back offset is **inferred** |
| 0x404c, 0x4054, 0x405c | diagnostic region address high and low, diagnostic mode | order; the three zero stores are **established**, the roles **inferred** from position beside the 0x401c/0x4024 pair (`board/board-registers.md`) |
| 0x10bc | store of 0 **established** (`odsyReset`, re-read 2026-11-10); the earlier reading "swap on retrace when 0" is **unknown** and sits badly with the per-slot bitmap reading of 0x10b4 and 0x10bc in section 6, so treat the register as a per-slot swap enable or pending bitmap (**inferred**) until a consumer is read | the zero store |
| 0x10cc | per-window-id "display buffer B" clear (all ones = every id shows buffer A) | the all-ones store is **established** (32-bit store of -1, re-read 2026-11-10); the clear-port role is **inferred** from its pairing with the buffer-select readback at 0x10d4 (`board/interrupts-fifo-reset.md`) |
| 0x1004 | board configuration (`board/README.md`) | the SDRAM fields and the reset pulse |
| 0x34, 0x3c, 0x5c | crossbar widget registers: interrupt destination upper and lower address, interrupt configuration | order in `odsyReset` |

**established** as stores for every row; the roles are **inferred** (order and value) except 0x1014, 0x1034 and 0x1004, whose uses are described elsewhere in this document. 0x4004/0x400c (context save address, section 4) are not written in the reset of either release.

### Field layouts the values suggest

- **0x4044, software-sync mode** (6.5.30 writes the master id in bits 7:4 and fixed bits 16, 15:14 and 3:2). Read as an extent in bits 3:0 (0xc), a destination widget in bits 7:4, an enable byte in bits 15:8 (0xc0) and a coherent bit 16, the word is plausible, but the field meanings are **unknown** from the binaries read here. A read of how the host allocates the software-sync write-back region (its alignment) would settle the extent field.
- **0x4014, glGet write-back offset** (6.5.30: 0x12, bit 18, bit 24 and the master id in bits 23:20). Read as a cache-line offset of 18 in the low bits and a destination widget in bits 23:20, the offset of 18 cache lines of 128 bytes is 2304 bytes, which is exactly where libGLcore's glGet descriptor table of `opengl/opengl.md` starts (the pointer minus 2304 is the record). **inferred**: that this register makes the board write glGet results there; the board's write itself is not observable in software. The other fields (bits 19:16, bit 24) are **unknown**. Test that would settle them: read how the host side sizes and aligns the glGet descriptor page the offset points into (the allocation behind the context pointer at 0x16d24, `opengl/opengl.md`), which bounds the offset's width and any alignment bits; bit 24 and bits 19:16 beyond that need either the microcode routine that consumes the register or a board capture of the write-back.
- **0x1054, vectors.** The 6.5.30 bytes hold sources 4, 3, 2 and 1 from bit 31 down (section 6), and sources 4, 3, 2, 1 are the ssync, retrace, DMA and flag handlers. **established.**
- **0x1044, interrupt control high.** Bit 29 set, bits 28:19 one ten-bit interrupt header group (target at 28:25, the value 7 at 24:22, zeros at 21:20, bit 19 set), bits 18:16 three enables (`odsyDisableInterrupts` clears exactly these) and bits 15:0 address bits 47:32: the stored layout is **established** (`odsyInitInterrupts`, [interrupts-fifo-reset.md](../board/interrupts-fifo-reset.md), "The interrupt header fields"); reading the group as barrier, transaction number and destination widget is **inferred**. Which of bits 18:16 is which enable: **inferred** ascending order DMA, retrace, software sync (no store separates them).
- **0x105c, interrupt header.** Three of the same ten-bit groups at bits 9:0, 19:10 and 29:20, each bit 0 set, bits 2:1 zero, bits 5:3 the value 7 and bits 9:6 the 4-bit target: **established** as stores. The five bits 5:1 equal 0x1c, the value also in 0x1044 bits 24:20 and 0x5c bits 12:8. Roles (barrier, transaction number, destination widget) **inferred**; a group-to-source assignment is **inferred** (the three groups serve DMA, retrace and software sync in order; the flag source uses the group in 0x1044).
- **0x5c, widget interrupt configuration.** 6.5.30 writes 0xff in bits 7:0, 0x1c in bits 12:8 (matching 0x1044) and bit 13. **inferred**: an interrupt enable mask, a transaction number and a barrier bit; the widths are **unknown**. **Test that settles it:** the same published widget interface specification as the 0x105c item above: its interrupt configuration register's field widths, compared with the 8, 5 and 1 bits the kernel's constants occupy.
- **0x34, widget interrupt destination upper.** Bits 31:24 vector, bits 23:21 three enables, bits 19:16 target widget, bits 15:0 address bits 47:32: **inferred** from the stored value and the vector bytes of 0x1054. What the three enables are is **unknown**. `odsyDisableInterrupts` clears bit 21 only. **Test that settles it:** the published widget interface specification's interrupt destination register, and for bit 21 a read of which interrupt `odsyDisableInterrupts` silences and what stays live afterward.

### Flags bits 12 and 26

- **Bit 12 is CONTEXT-SWITCH DONE** in the 6.5.30 print table, and status0 has a matching "context switch active" bit. **inferred**: the board sets it when a save or switch requested through +0x118000 completes; the driver polls the completion word in the record instead (section 4), which is why no code tests the bit.
- **Bit 26 has no name.** The 6.5.30 print table does not name it, and no code tests it. **unknown: no shipped software or published source depends on it.** Routes tried: every reader of 0x1014 in both 6.5.30 kernels and the 6.5.30 `%R` print table.

### Board reset control 0x100c and the abort register

6.5.30's 0x100c sequence on older hosts writes 0x16d (built bit by bit as 0x100, 0x40, 0x20, 0x8, 0x4, 0x1), waits 200 ms and writes 0 to the register: six bits set together and cleared together (the 0x200 form is not cleared by the driver). **inferred** that 0x100c aborts six units of the board at once; which bit is which: **unknown**, nothing tests a single bit. The other form, 0x200 held for one second (newer hosts and all of IP35), is **unknown**. A read of the board-side handling of the 0x100c bits in the microcode or in the host-interface registers (`PBJ.h`) would settle both.

**Update (6.5.7 textport source).** The register is named `abort` in the standalone library's `odsyReset`. The routine sets six flags together and clears them, then pulses a separate DBE soft-reset flag. A seventh flag, the one-shot board reset, is commented out in the source because the source says it froze the system. The six flags are, in the source's order, the FIFO flush, DMA engine, copy engine, PIO format state, DMA format state and sync logic. Those meanings are **inferred** from the flag names. The six bits of 0x16d fit the six flags, and the 6.5.30 constant is built in the source's order, so the bit-to-flag pairing is **inferred** (0x100 = FIFO flush, 0x40 = DMA engine, 0x20 = copy engine, 0x8 = PIO format, 0x4 = DMA format, 0x1 = sync logic); no held header gives the values. The 0x200 form is **inferred** to be the one-shot board reset (or the DBE soft reset). Detail and the recovery sequence: [board/interrupts-fifo-reset.md](../board/interrupts-fifo-reset.md), "Taking the board back after a crash or a lost manager".

## 11. Public driver cross-check

The `references/code/openbsd/` submodule pins the last commit before the OpenBSD sgi port was retired (7011342f6a72, May 2021). Its VPro driver is `sys/arch/sgi/xbow/odyssey.c` with `odysseyreg.h`, `odysseyvar.h` and the manual page `share/man/man4/man4.sgi/odyssey.4`; the raster-op values come from `sys/arch/sgi/dev/gl.h`. It is a text-console driver for 1280x1024, 32-bit colour: it sets the board up from the firmware's state, fills, copies and draws glyphs, and nothing else. It never touches interrupts, flow control, context save, DMA, windows or the cursor. Labels: **agrees** means the public driver and the IRIX-binary entry say the same thing, so the entry now has two independent sources; **adds** is a fact the binaries had not recorded; **differs** points at an entry in `questions/README.md`.

The `references/code/linux/` submodule (d89e1d186ec9) has no VPro driver. For the Octane (IP30) it carries only crossbar enumeration, so the cross-check is of the widget header and widget identity.

### What `odyssey.c` programs, with the existing entry it is checked against

| Public driver (file and line) | Existing entry | Result |
|---|---|---|
| `odysseyreg.h:30` command FIFO at 0x110000, written as 32-bit words only (`odyssey.c:331-482`, `716-936`) | `board/board-registers.md` "FIFO ports and windows", 0x110000 | **agrees** |
| `odysseyreg.h:31`, `odyssey.c:454-482` display-side port at 0x400000 (the header calls it the data FIFO), written as 64-bit stores | `board/board-registers.md`, 0x400000: 64-bit stores only, header word then data word | **agrees**; the public name is the display FIFO of `pbj/README.md` |
| `odysseyreg.h:22-23` register window of 0x410000 bytes from board offset 0 | the windows table above: ports up to the display FIFO at 0x400000 | **agrees** (the window ends just past the display FIFO) |
| `odyssey.c:487-500` waits for status0 (0x1064) bit 17 (`odysseyreg.h:27`) to be set before it queues more commands, with a 1 s timeout | `board/board-registers.md` 0x1064 and `BUZZ.h` `STATUS0_CFIFO_LW`: bit 17 is "command FIFO below low-water" | **agrees**; the driver defines bit 15 (`odysseyreg.h:26`, high water) and never tests it, matching `STATUS0_CFIFO_HW` |
| `odyssey.c:503-516` loops until register 0x106c masked with 0x7f is zero (`odysseyreg.h:28` calls it a DBE status) | `board/board-registers.md` 0x106c: bits 6:0 are the display FIFO fill | **agrees**; the driver checks for an empty FIFO before every 16 display-port writes (`odyssey.c:454-456`, `469-471`), so the FIFO holds at least 16 entries: consistent with `DISPLAY.h`, whose kernel waits for a level of 15 or less |
| `odyssey.c:331-350` sequencer register writes in the form `((0x20 + r) << 24) \| 0x8000 \| value` for r = 0 to 21, including 0x27008000 and 0x2e008380; registers 0x26, 0x2b and 0x2d are not written | section 4 pass 5 item 5 (the full restore skips r = 6, 11, 13, 15, 16), [`ucode/buzz_ucode.md`](../../software/ucode/buzz_ucode.md) (0x27008000, 0x2e008380) | **agrees** for the form and for 0x26, 0x2b and 0x2d; the driver does write 0x2f and 0x30 (`odyssey.c:343-344`) where the restore skips them, which fits their being vertex-word registers that the restore replays separately: **inferred**, not a difference |
| `odyssey.c:345-396` register 0x31 set to 0, `0x9080bda2` plus 16 words, then register 0x31 left at 0x1e0 (`odyssey.c:350`); register 0x34 at index 0 with `0x9080bdc8` plus 16 words, then index 0x10 with `0x908091df` plus 4 words | section 4 pass 5 items 1 and 4: register 0x31 as table index with `0x9080bda2`, register 0x34 as a 68-word table with `0x9080bdc8` (16 words) and `0x908091df` (4 words) | **agrees**, same word counts and order |
| `odyssey.c:398-446` raster-block words: `0x0001203b`, `0x0001084a`, `0x00010845`, `0x0001141b`, `0x00011c16`, `0x0001204b` with their start-up operands | [`words.md`](words.md) and `buzz/README.md` section 8 block tables | **adds**: a second source for the order and operand values a bring-up sends; compare against `odsyRestoreRaster` (section 8) before treating any operand as a board default |
| `odyssey.c:716-733`, `odysseyreg.h:39`: block 0x004 (`0x00010404`) with operand 0x00100000 before a raster op, then block 0x022 (`0x00010422`) with the operation, then a restore to GL_COPY (3) | [`words.md`](words.md) `0x00010404`: bit 20 is colour logic-op enable; [`tokens.md`](tokens.md) 0x022: bits 3:0 are the GL enum minus 0x1500 | **agrees**; the values in `gl.h:23-38` are exactly 0 (clear) to 15 (set) in GL order, with XOR 6 (`odyssey.c:798`) used for the cursor block |
| `odyssey.c:737-752` copy: `0x00010658` with operand 0x00120000, `0x00002031`, `0x00002000`, source, `0x80502050`, size, `0x82223042`, `0x00002000`, destination, `0x3222204b`; source and destination words carry x in the low half and y in the high half, size carries width and height the same way | [`words.md`](words.md), `kernel/kernel.md`: block 0x258 with operand 0x00120000 is sent before every rectangle copy; `opengl/opengl.md` section on the eight-word class-0 pixel-copy command | block 0x258 **agrees**; the remaining words are the same copy command seen from the public side, so check them against the eight-word form in `opengl/opengl.md` (**inferred** equivalence) and take the x and y packing as **adds** |
| `odyssey.c:756-782`, `odysseyreg.h:37-43`: fill = `0x00014400` with operand 7 (`OPENGL_QUADS`), `0xc580cc08` and three colour bytes, four `0x8080c800` integer vertices, `0x00014001`; the colour-select sequencer words are `0x22008000` and `0x23008002` (`odyssey.c:333-334`) | section 2 opcode table (Color3 ub `0xc580cc08`, Vertex2 integer `0x8080c800`), `opengl/opengl.md` fill path and its RGB-form pair `0x22008000`, `0x23008002` | **agrees**; the public source names operand 7 as quads, which turns the **inferred** quad reading in `opengl/opengl.md` into the driver's stated expectation (not proof of what the board does) |
| `odyssey.c:467-483` gamma ramp: 0x600 entries at colour-map index 0x1a00 + i, each the 10-bit value packed three times (R 29:20, G 19:10, B 9:0), written with a type-3 header `0x30000001 \| (index << 14)`; the value rises by 1 per 4 entries to 0x7f, by 1 per 2 to 0xff, then by 1 to 0x3ff | `DISPLAY.h` cmap entry format and group 26 (0x1a) as the gamma map, `display/README.md` | **agrees** for the entry format and the type-3 header; **adds** the ramp's length (0x600 entries) and shape, and that its base index is group 26 << 8 (**inferred**: 256 entries per group) |
| `odyssey.c:454-461` writes 0x2900 + i for i = 0 to 31 with a type-3 header and the low word `0x905215a6` | `DISPLAY.h` section 2: table A id 10 is `0x5215a6` (24-bit TrueColor, gamma group 26, low nibble 6); the kernel uses a type-7 header for a mode switch | the low 24 bits **agree** with id 10, and type 3 is the "apply at once" type used at start-up (`PBJ.h` section 2); bits 31:24 (0x90) **differ**, see `questions/README.md`, "Display-mode word bits 31:24" |
| `odyssey.c:463-465` cursor control 0x2581 written 0 with a type-3 header at start-up | `pbj/README.md` 0x2581: `odsyInitDBE` ends by sending 0 here | **agrees** on the value; the kernel's later cursor writes use type 7 |
| `odyssey.c:846-936` glyph path: sequencer register 0x29 set to 0x12f (`0x2900812f`, restored to 0xd6 at `odyssey.c:924`), `0x00014400` with operand 0xa, `0xcf80a92f` with ten operands (four zeros, then the glyph corners as IEEE floats from `ieee754_sp`, `odyssey.c:1049-1069`, and zeros), a `0x8080c800` vertex, `0x00004570` with operand `0x0f00104c`, the bare word `0x00000071`, then per glyph row `0x00004570` with `0x0fd1104c`, `0x00000071`, and pixel chunks led by `0x00014011 \| (count << 10)`, count at most 14, one 32-bit colour word per pixel | `opengl/opengl.md` "PIO draw" and "Per-visual pixel format records"; [`words.md`](words.md) `0xcf80a92f`; [`ucode/buzz_isa.md`](../../software/ucode/buzz_isa.md) (register 0x29 is the vertex routine start, opcode 0x12f names the entry) | **agrees** with the whole shape: the same begin with operand 10, the ten-operand `0xcf80a92f` (opcode 0x12f, matching register 0x29), the Vertex2, `0x00004570` plus one operand, bare `0x71`, then chunks led by `0x00014000 \| (count << 10) \| id` with id 0x11, the format-record id that `opengl/opengl.md` gives for 24-bit TrueColor. Two points do not fit the pass 12 reading of the `0x170` operand: see `questions/README.md`, "Block 0x170 operand in the public glyph path". The count limit of 14 is below the 15 the code of `odsyDrawImagePIO` uses; the board's limit stays as the field allows (**unknown**; **test that settles it:** send a count of 15 and one above it in a chunk and read back the pixels, or find the width of the count field in a published description of the board's command word) |

### Crossbar widget identity (`references/code/linux/`)

| Public source (file and line) | Existing entry | Result |
|---|---|---|
| `arch/mips/include/asm/xtalk/xwidget.h:18-28` widget header offsets 0x04 to 0x54 and `:31-36` ID fields (revision 31:28, part 27:12, manufacturer 11:1) | `board/board-registers.md` crossbar header, `board/README.md` revision word | **agrees** (the registers entry already cites this header) |
| `xwidget.h:90,106` Odyssey manufacturer 0x023 and part 0xc013 | `board/board-registers.md` 0x4: part 0xc013, manufacturer 35 | **agrees** |
| `xwidget.h:149-153` Odyssey revisions: nibble 1 is "A", nibble 2 is "B", nothing else named | `board/README.md` revision word and `pbj/README.md`: the shipped kernel accepts 1, 2, 3 and 9 to 15, and gfxinit prints the letter from the variant flag | **differs**, see `questions/README.md`, "Odyssey revision letters" |
| `arch/mips/sgi-ip30/ip30-xtalk.c:23-27` Octane widget numbers (crossbar 0, HEART 8, base I/O bridge 15), `:18-23` small-window base `0x10000000 \| (widget << 24)`, each window 16 MB, `:31-33,137-146` link-alive bit 31 of the crossbar link status at 0x114 + 0x40 * (widget - 8) | no entry; `board/README.md` has no crossbar-side facts | **adds**; widgets 9 to 14 are where the graphics board can sit, and Linux has no code that touches a graphics widget |

Linux has no VPro driver and no register definition beyond the widget header, so the other 0x1000-block registers, the interrupt routing, flow control and context save rest on the IRIX binaries alone.

## 12. Byte order of 64-bit stores to the FIFO ports

Does a 64-bit store to the command or display FIFO port deliver its upper half first?

- **established.** Shipped software always builds a 64-bit FIFO store from two consecutive stream words, the earlier in the upper 32 bits: the command word or display header high, its operand low. Seen in the five FIFO set-up doublewords, the two DMA kick doublewords and every display-FIFO store ([board FIFO ports](../board/fifo-ports-and-credits.md#byte-lanes-what-a-little-endian-cpu-changes), [display FIFO header](../pbj/registers.md)). The display FIFO runs a header's data words on across stores, so the port reads as a stream of 32-bit words, upper half first, not as aligned pairs. Source: the 6.5.30m kernel and X module constants and stores cited on those pages.
- **established** (IRIX 6.5.7 source, standalone driver). The same pairing: its doubleword helper takes two words, its text-port and board-manager code feed it the stream's words in order (an odd word waits for its partner), and its FIFO set-up and sync-timeout stores pass the command word first and the operand second. The helper that places the two arguments in the halves is defined in a header the tree does not hold, so the half order itself is read from the 6.5.30m constants above, not from source.
- **inferred.** The board takes the upper half first: a command word has to be seen before the operand it counts, and no shipped store uses the other order.
- **unknown.** What the board does with a doubleword whose halves are the other way round, and which lane takes a lone 32-bit store from a little-endian host (the second is in the board page above). Nothing shipped does either. Would be settled by a bus capture of one doubleword store to the command port, or the widget specification.

## 13. V6 and V8 against V10 and V12

V6 and V8 carry BUZZ revision type A (revision A.1 on the published captures), V10 and V12 type B (B.1 and B.2). Memory size is the other axis: 32 MB for V6 and V10, 128 MB for V8 and V12. This section lists every place software tests the type and what it does there. The type is the only board-generation input any shipped software reads; V6 against V8 and V10 against V12 differ in software by memory size alone.

**How software tells the types apart.** **established** (6.5.30m kernel, and the IRIX 6.5.7 standalone driver's board-information code, which splits the same way): bits 31:28 of board +0x04 are the BUZZ revision; values 1 to 3 are type A, 9 to 15 type B (revision stored minus 8), 0 and 4 to 8 are rejected. The 6.5.7 inventory header names the two types "Buzz Rev A" and "Buzz Rev B", and its `hinv` printed "Odyssey" and "Odyssey+" for them. The 6.5.30 `hinv` names the board from the type and the memory size, and PB&J reports version 1 on all four ([board identity](../board/README.md#the-revision-nibble-the-letter-and-the-inventory-name)). The printed number is the stored revision minus 1, so A.1 is stored revision 2 (nibble 2) and B.1 is nibble 10; **inferred** for the nibble of A.1, since no capture pairs a raw nibble with an A print.

**What the kernel does differently by type.** **established** (6.5.30m `odyssey.a`; [kernel notes](../../software/kernel/kernel.md), [driver functions](../../software/kernel/driver-functions.md)):

- A pixel-transfer request that sets flag bit 3 is cut into chunks ending on a multiple of 64 rows on type A and 128 rows on type B.
- The kernel option `monitor=72hz` picks the 1280 x 1024 72 Hz console timing only on type B.
- The inventory word carries the type, so `hinv` prints V6 or V8 against V10 or V12.
- Not by type: a scan of the IP30 `odyssey.a` disassembly for loads at record +280 finds only the readers above, none in the microcode loader or the FIFO set-up, and `gfxinit` builds the image name from two constant strings with no type in it, so both types run the same `buzz_xform.bin` (**established** for the scan; that no other path reads the flag is **inferred**). The pixel-clock part follows the separate board-revision strap at record +292, not the BUZZ type; the IRIX 6.5.7 source also picks the clock part and its genlock settings by that strap ("board revision below 1"): **established**.

**What the GL library does differently by type.** **established** (`GetBoardInfo`, N32 `libGLcore.so` 6.5.30m, [listing](../../software/opengl/asm/ODYSSEY/ody_context.s); the three words it reads come from the kernel's board-information reply: memory at +0x34, BUZZ revision at +0x40, type at +0x50). The capability word at context +0x7b70 starts at 0x10 and then differs:

| | type A | type B |
|---|---|---|
| default capability word | 0x410 | 0x8003b3 |
| bits 0 and 1 | set only when the revision word is 2 or more | always set |
| minimum area, in pixels, for handing a clear to the kernel's fill (context +0x19dd4) | 10000 | 160000 |
| row-count word read by the pixel-copy and DMA-to-board paths, which use it minus 16 as a row limit (context +0x21eec) | 64 | 128 |
| other bits set | bit 10 (0x400) | bits 5, 7, 8, 9 and 23 |

These are the defaults: the routine's tail was read in full, and it then reads a series of environment variables that each set or clear one capability bit (bits 1, 4, 6, 20, 21 and 22 among them), so a set variable changes the word. The defaults per type are **established** from the listing.

What the bits gate, from the library routines that test them (the listings are under `software/opengl/asm/ODYSSEY/`; **established** for each test, **unknown** for what the board does with the result):

- Bit 0 clear: a `glStencilMask` that is neither zero nor all ones within the stencil planes is reported as unsupported and replaced with all ones (`__glOdyim_StencilMask`). So on a type A board of revision 1 (A.0) the library keeps a full stencil write mask whatever the application asked.
- Bit 1: the copy-pixels path (`__glOdysseyImageMovePixelsCopy`); `GL_ODY_COPY_PIXELS` overrides it.
- Bit 4 (both types): the clear may go to the kernel's fill when the area is at least the threshold above; `GL_ODY_FAST_CLEAR` overrides it.
- Bit 7 (type B only): tested in the image-chain builders (`__glOdysseyImageChainCreate`, `ImageChainBuildColorChain`, `ImageChainAddOpScaleBias`), the transfer-parameter routine (`__glOdysseyImageCalcXferWriteParams`), the download step and the convolution routines (`RenderFunc_Convolve`, `RenderFunc_FastConvolve`, `RenderFunc_Convolve24BitMode`, `ConvolutionClampToZero`). With it clear the library converts signed pixel types on the host; the rule is in [pixel-paths.md](pixel-paths.md). What the convolution branches change is not read: **unknown**.
- Bit 10 (type A only): the board-to-host pixel read passes a different mode value (0 instead of 2) when a second context word is nonzero and bit 2 of the word at context +0x718 is set (`__glOdysseyImageMovePixelsDMAtoHost`); what that value selects is **unknown**.
- Bits 5, 8, 9 and 23 (type B): no test of them was found in the listings; a scan of loads of the capability word followed by a mask or shift may have missed a path. **Unknown.**
- Bits 16 to 22 stay clear on both types (only a type value of 2, which the kernel never reports, sets them). `GL_ODY_REVB_SMALL_TILES_COPYPIXEL` is clear by default on both.
- The largest texture side, 512 or 2048, follows memory size (128 MB or more), not type.

**What the X module does differently by type.** **established** (`odyssey.so`; [board identity](../board/README.md#the-revision-nibble-the-letter-and-the-inventory-name), [display](../display/README.md)): on type A revision A.1 it refuses video formats whose pixel clock lies strictly between 109 and 194 MHz, refuses 16-byte depth with a `1280x1024_60` format, and defaults to `1280x720_72`; with 128 MB the type picks which 12-bit visuals are offered.

**What is not known: whether the two types rasterise differently.** **unknown.** Nothing above changes a command word, a register value or a microcode routine by type: every difference is a host-side choice of path, threshold or refusal. A published SGI post (published-sources.md, "10 and 12-bit colour", unverified) calls V10 the newer generation and says V10 and V12 beat V6 and V8 while textures fit in board memory, which fits a faster type B but gives no output difference. Whether fill rate, texture rate, the pipe count, depth or colour rounding, antialiasing or the A.0 stencil mask differ in the chip is **unknown**. Would be settled by drawing one of the field diagnostics' stored streams on a type A and a type B board and comparing frames, or by a published BUZZ revision note; the repository's only board frames are from a V10 and from the vendor's simulator ([measured.md](measured.md), [raster.md](raster.md)).

## 14. The raster runs behind the CPU: the queue and the host-write fence

**Does drawing run behind the CPU?** **established** (published): yes. The VPro porting guide (007-4271-001, p. 7) says commands go to a deep command FIFO holding about a millisecond of commands, that the FIFO can hold several streams so a context switch does not wait for it to drain, and that the cost is a latency of up to the FIFO's size, "only apparent to operations that require a round trip to the graphics, such as glReadPixels". A US patent on the architecture says "nominally 1 ms of latency" ([published sources](../../references/documents/published-sources.md), sources 2 and 5). The kernel configures 32,768 words with high and low marks at 32,192 and 24,144 words and gives the CPU at most 256 eight-byte credits, so in practice the credit window, not the FIFO, holds a writer back ([credits and FIFO depth](../board/interrupts-fifo-reset.md#command-fifo-and-credits)). A credit returns when the board takes the word in, not when it has drawn it (**inferred**, same page).

**What lets software wait for the raster.** Three things; none is a read of the FIFO level, which shows only that commands were taken.

- **The tag write-back (the host-write fence), word `0x00010a5a`.** Layout, **established** as what software sends: class-1 block 0x25a, COUNT 2; operand 0 is the slot number in bits 14:0 with bit 15 as a flag; operand 1 is a 16-bit tag. **inferred** (nothing reads the board side): the board writes the tag as a big-endian halfword at the software-sync region's base plus twice the slot, the base being the physical address the kernel stores in 0x4034 (bits 47:32) and 0x403c (bits 31:0); the kernel and library read it back with a halfword load ([completion tag](../dma/README.md), [register rows](#the-reset-store-sequence)). Senders: the kernel's DMA and swap paths set bit 15, and libGLcore's finish and its state-query routine (`__glOdyGetFromHardware`) leave it clear and poll the halfword. **inferred:** bit 15 asks for one software-sync interrupt after the write (source 4 of [section 6](#6-interrupt-sources-routing-and-the-handlers-not-covered-earlier)); the handler retires finished DMA requests and releases waiting buffer swaps. With bit 15 clear no interrupt is expected, which is why the library polls.
- **Ordering the tag gives against drawing.** **established** as driver reliance: the kernel treats a tag at or past its target as "earlier drawing is done" before it swaps buffers, and `glFinish` waits on the halfword. So the board must write the tag after the drawing sent before it. Whether it writes the tag when it reads the word from the FIFO or only after the raster has finished the earlier work, and the width of any gap between the two, is **unknown**. The settle words the library puts in front of it ([words.md](words.md#framing-and-synchronisation-words-stored-to-the-fifo)) show that software expects the primitive in flight to drain first.
- **Against a host-write DMA (a read-back).** **established** (driver): the kernel clears flag bit 11, sends one kick pair per work-list entry, then the primitive end, the settle words and a tag with bit 15 set, and calls the request finished only when the tag has been seen and, for a read that asked for it, the DMA-done interrupt has also arrived. **inferred:** the tag orders the request after the drawing before it in the stream, but does not by itself show that the read's data has landed in host memory; the DMA-done interrupt does. Whether the engine writes host memory in order with the raster, and whether the tag can overtake the last DMA data, is **unknown**.
- **A hardware sync token.** **established** (IRIX 6.5.7 standalone driver): the text-port code ends its drawing routines with a "hardware sync" built from two flags, command-FIFO wait and pixel-pipe source (read as "the command FIFO waits for the pixel pipe": **inferred** from the names), and sends a frame-buffer flush after geometry so pixels reach memory; the driver notes that the standalone build panics without the sync. Status register 0x1064 has three two-bit fields (raster, command FIFO, DMA) that record whether the last sync came from the DMA engine or the pixel pipe ([BUZZ.h](BUZZ.h), `STATUS0_*_SYNC_SRC`). Register 0x7f0 sets the sync timeout (below). Whether 6.5.30m software sends such a token was not searched; the words that carry it are not in the held source.

**Register 0x7f0.** **Software expectation** (a comment in the IRIX 6.5.7 standalone driver): the command it stores is named the sync timeout and carries a count of BUZZ clocks; the driver's own figure for the value 10^9 is five seconds at 200 MHz (the clock rate is the driver's statement, **inferred** as a board fact). Expiry raises the sync-timeout flag, bit 1 of the flags register 0x1014 (**inferred** from the name and the position).

**Unknown, and what would settle it.** (1) Whether the tag write waits for the raster to finish earlier work: a capture of one draw followed by a tag, timing the host write against the frame-buffer result. (2) Whether DMA data and the tag reach host memory in order: a capture of a read-back's host writes. Both are filed in `questions/README.md`.

## Bring-up sequence

The order software brings the board up, with the page that holds each step. **established** unless marked (IRIX 6.5.30m IP30 and IP35 kernel objects, the N32 `libGLcore.so`).

1. **Before the kernel attaches (textport).** `odsy_earlyinit` finds the board and calls `odsyReset`, then registers the text console ([kernel notes](../../software/kernel/kernel.md#odsyreset-order-of-operations)). The PROM runs a copy of the same reset ([firmware images](../../software/firmware/firmware-images.md)).
2. **Reset.** `odsyLowLevelReset` pulses board 0x100c (two forms by host chip), the widget control word +0x24 and the memory word 0x1004 are written, then the 0x1000 and 0x4000 register groups are zeroed in a fixed order ([the reset store sequence](#the-reset-store-sequence), [board reset](../board/interrupts-fifo-reset.md)).
3. **Initialise.** `gf_OdsyInitialize` makes up to six attempts of: `odsyReset`, allocate the flow-control object, wait for the FIFO level word 0x106c bits 15:7 to read zero, pulse 0x1084 as 0, 1, 0, write the flow configuration word to 0x1074 and call `odsyInitCfifo` ([kernel notes](../../software/kernel/kernel.md#initialise-and-start-gf_odsyinitialize-gf_odsystart-odsyinitdma)).
4. **Command FIFO set-up (`odsyInitCfifo`).** In order: block 0x054 with 0 and 0x0fffffff; the five water-mark stores (0x6b0, 0x6b1, 0x6b3, 0x6b2, 0x7b5); a 2000 microsecond delay; a read of board +0x201594 that must equal 0x003d0046 (otherwise flow control is dropped and the call fails); the microcode header words 0x2e008380, 0x2600807f, 0x27008000 and 12288 microcode words from the kernel's array; then 0x7f0 = 0x3b9aca00. Flow control is attached after it ([BUZZ.h](BUZZ.h), "Command FIFO initialisation"; [section 1](#1-ip35-against-ip30-command-fifo-set-up-water-marks-flow-control)).
5. **Interrupts and DMA.** `odsyInitMM`, `odsyInitDMA`, `odsyInitRetrace` and `odsyInitInterrupts` run in `gf_OdsyInitialize`; interrupt routing is in [section 6](#6-interrupt-sources-routing-and-the-handlers-not-covered-earlier).
6. **Start.** `gf_OdsyStart` stores 127 (no context) in the current-slot word, sets up the drawables, and writes the software-sync region address to 0x4034 and 0x403c.
7. **Transform microcode.** `gfxinit` selects `/usr/gfx/ucode/ODSY/buzz_xform.bin` and uploads it through `odsyDownloadUcode` (class 0x27 write address, then six halfwords an instruction, last halfword first; a start at or past entry 2047 is rejected). The kernel's own copy loaded in step 4 is an older build of the same program ([buzz_ucode.md](../../software/ucode/buzz_ucode.md), [buzz_isa.md](../../software/ucode/buzz_isa.md)). The microcode is entered by writing a record number to a sequencer register ([the summary above](#where-to-find)).
8. **First context.** The first switch-in finds the current-slot word at 127 and does a full replay of the context's saved state; the library sends the context default words ([fresh-context.md](fresh-context.md#the-kernels-decision-in-gf_odsypcxswap), [attribute word defaults](#attribute-word-defaults-odsyresethwshadow)). Display and back-end bring-up is [PB&J](../pbj/README.md) and the [board](../board/README.md).

Order of the steps relative to each other inside `gf_OdsyInitialize` after step 4 is **established** by the routine's call order (kernel notes above); that every step is needed, or what the board does if one is skipped, is **unknown**: every driver does all of them. Would be settled by a bring-up with steps left out on a board, which no software evidence can replace.

## Reset values of drawing state

**unknown** for every drawing-state register: none of the senders listed below relies on a reset value, because each sends its state before drawing (read in the routines named; other paths were not checked). A model may pick any value and should say it is a pick. What the software sends first is **established** as software behaviour, not as a hardware reset value.

- **Draw mask (block 0x024).** The kernel textport sends it before every primitive, the buffer-select push sends it on bind and swap, and the kernel's state replay includes it; the X server sends it before drawing, its first value untraced (**inferred**). A reset of 3 (both eyes of buffer 0) would match every stock path's first value.
- **Colour mode.** The kernel textport sends the index form (`0x22008001`, `0x23008003`) before every fill; the OpenBSD console sends the RGB form (`0x22008000`, `0x23008002`) before its fill; the X server's fill routines send constants for both (**inferred**). Current colour index record: no shipped path draws in index mode without sending an index word.
- **Transform, raster and geometry state** (lighting constants, depth function, write masks, clip rectangles): board start stores 127 ("no context") in the current-slot word; the context swap takes its full-replay path when that word is 127 or 0 or the incoming context's saved word is zero ([fresh-context.md](fresh-context.md)). The library's make-current and swap send the window origin, clip and id-compare blocks (0x0841, 0x204b, 0x0840: [software-expectations.md](software-expectations.md#drawable-id-test-block-0x040)).
- **Geometry program memory.** Reset content unknown; the kernel loads 12,288 words in `odsyInitCfifo` before any context, and the microcode download loads again.
- **Depth plane contents.** Unknown; the depth-clear word is unknown ([raster.md](raster.md#the-depth-clear)); no routine read here reads depth before a clear.
- **Registers.** The reset stores and the register values the driver writes are in [the reset store sequence](#the-reset-store-sequence) and [the fields the binaries cannot settle](#reset-the-fields-the-binaries-cannot-settle); the 0x28 widget request timeout read as 0x000fffff in a PROM print is in [board registers](../board/board-registers.md).

Would be settled by a read of the drawing-state registers after a reset and before any context is bound, which no software does.

## Error behaviour

What the board reports and what software does about it. What the code does is **established** from the kernel objects. What each flag bit means in hardware is a **software expectation**: the names and per-bit actions come from the driver's own tables, and no hardware document names the bits.

- **Flags register 0x1014.** Each error source has a flag bit (command push error 28, command FIFO overflow 27, display back-end overflow 24, transform data, instruction, microcode and parameter-table overflow 23 to 20, privilege violation 13, DMA command overflow 10, illegal output format 8, multiple-get 7, ECC 4 to 2, sync timeout 1, heuristic overflow 0). Names and the handler's per-bit action are in [BUZZ.h](BUZZ.h), "Flags interrupt handler". The handler logs the bit, and if the raw flags intersect 0x39f02587 it calls `odsy_teardown` and shuts the board down (bits 29, 28, 27, 24 to 20, 13, 10, 8, 7, 2, 1, 0; not the ECC-correctable bits, the stalled clock, the cross-talk stall, host flag, DMA done or high water). The test uses the raw flags, so a disabled flag still tears the board down when any other interrupt arrives. The start-up enable mask is 0x79e4259e if the shadow starts at zero (**inferred**).
- **Crossbar error interrupt.** `odsyXtErrorInterrupt` tests bit 8 (response timeout), bit 7 (address error, the only case that tears the board down) and bit 6 (packet format error) of the widget error word, prints the header, and clears it ([BUZZ.h](BUZZ.h)).
- **Command FIFO full.** Software avoids it with credits and descheduling; a board-side overflow is a flagged fatal error (flag 27, **inferred** from the name and the teardown mask). What the host chip does to a CPU store at zero credits, and whether the board refuses or overwrites excess data: **unknown**. Raising flag 27 on overflow is implied by the binaries; whether data is discarded or overwritten is not. Would be settled by posting stores with the consumer stopped, which needs a board ([credits and FIFO depth](../board/interrupts-fifo-reset.md#command-fifo-and-credits)).
- **A command the board does not decode.** Unknown ids: the shipped words with bit 23 clear take no operands and with bit 23 set COUNT operands (**inferred**); what the board does with an unknown id is **unknown** ([where to find](#where-to-find), [questions](../../questions/README.md)). The microcode loader rejects a start address at or above 2047 or a range past 2048 (host side, `odsyDownloadUcode`). The library's `glBegin` raises `GL_INVALID_ENUM` for a primitive type of 10 or more; the board's behaviour above 10 is unknown ([software-expectations.md](software-expectations.md#primitive-types-and-pixel-chunks-the-x-server-sends)).
- **Vertices outside the range.** With the library's preclip guard off, which is the default, w of zero or below and far out-of-window vertices reach the board unguarded; the board's behaviour is **unknown** ([numeric-formats.md](numeric-formats.md#2-transform-clip-and-perspective-divide), [software-expectations.md](software-expectations.md#depth-divide-by-block-16-raster-position-depth-and-clip-planes)).
- **Context save timeout.** The kernel zeroes the completion word, requests a save and polls the word for 1500 ticks; on timeout it logs "CTXSW timeout" at severity 1 and tears the board down: the small-data word `odsy_actually_timeout` that would make it re-arm the timer instead is initialised to 1 and nothing stores to it ([section 4](#switch-out-ask-the-board-to-save)). What the board saves for each primitive type is unknown (the kernel has restore walkers for types 0 to 10: **inferred** that the board saves them all). A switch inside a primitive the board cannot save must still complete ([section 4](#4-context-save-and-restore-kernel-odsy_ctxswo)).
- **Replay rejection.** The kernel's attribute replay rejects a selected word whose operand count is zero unless it is one of the two edge-flag words `0x3000c02e` or `0x2f00c02e`, and prints `odsy: illegal attr restore cmd: NAME = 0xWORD` ([section 4](#4-context-save-and-restore-kernel-odsy_ctxswo)).
- **Attribute save page layout, software expectation (IRIX 6.5.30 IP30 `/unix` disassembly; what the kernel's replay reads, not a board measurement).** Attribute A's word for ring slot S is at page offset `0x100 + 16*A + 4*S` and its operands start at `0x300 + 64*A + 16*S`; the kernel sends the word, then as many operands as the word's bits 13:10 give. Each replay is driven by a two-word descriptor: one per held vertex at `0x8c + 8*S` for vertex slot S and one for the current values at `0x84`. Attribute A's 2-bit ring-slot selector is at bit `2*(16-A)` of the first descriptor word for A from 1 to 16 and at bit `2*(32-A)` of the second word for A 17 and 18; no other descriptor bits are read. The attribute numbers are 1 index, 2 colour, 3 normal, 4 tangent, 5 and 6 the two texture coordinates, 7 edge flag, 8 to 11 front ambient, diffuse, specular and emission, 12 front shininess, 14 to 16 back ambient, diffuse and specular, 17 back emission and 18 back shininess (the slot offsets in [driver-functions.md](../../software/kernel/driver-functions.md)). The kernel's replay reads attributes 1 to 12 and 14 to 18 and never rings 13 or 19; the library's own replay of a saved record reads 1 to 3, 5, 7 to 12 and 14 to 18 and never 4, 6, 13 or 19 (a software expectation from the N32 library). Attributes 5 and 6 are the ones the kernel's console messages call `texcoordA` and `texcoordB`, and their meaning beyond those names is **unknown**. A zero word, which is what a slot nobody wrote holds on a zeroed page, is rejected by the rule above. A page the board has never written holds the kernel's own template word in slot 0 of attribute 5 (`0xc380c41e`) and attribute 6 (`0xc480c426`), each with one operand.
- **Register 0x7f0, the sync timeout.** Expiry raises flag bit 1 (**inferred**, [section 14](#14-the-raster-runs-behind-the-cpu-the-queue-and-the-host-write-fence)).

## Timing and ordering

- **Posted writes and fences.** The kernel textport issues a MIPS `sync` after every FIFO store in its state set-up routine and brackets its other primitives with write-buffer flushes; none was found between `libGLcore`'s user FIFO stores in the routines read. The board accepts words in store order and needs no per-word fence (**inferred**) ([BUZZ.h](BUZZ.h), "Ordering of posted writes").
- **Settle and flush words.** `0x00010443` with a count (a drain wait), `0x00010046` (a filler) and `0x00010019` (a pipeline flush), in the sequences the drivers send after every textport primitive and in `glFlush` and `glFinish` ([BUZZ.h](BUZZ.h), "The settle sequence"; roles **inferred**).
- **The raster runs behind the CPU; the host-write fence.** [Section 14](#14-the-raster-runs-behind-the-cpu-the-queue-and-the-host-write-fence).
- **Credit return and the flow-control timers.** One credit is 8 bytes (software expectation: the driver shifts counts left by 3); the host waits ten 1 microsecond polls for credits to return before parking the writer, then a 1500-tick timeout ends in `odsyFifoTimeout` ([section 1](#flow-control), [credits and FIFO depth](../board/interrupts-fifo-reset.md#command-fifo-and-credits)). The credit-return latency and drain rate: **unknown** ([board](../board/interrupts-fifo-reset.md)).
- **Swap against queued drawing.** The buffer flip is direct 32-bit stores to 0x10bc, 0x10c4, 0x10cc and 0x10b4, each followed by `sync`; no command word names a swap. Ordering behind drawing is made in software: the tag write-back `0x0a5a` after the frame, the kernel's equality test, then the software-sync handler's 16-bit greater-or-equal compare. That the swap-register store is not ordered behind queued FIFO work is **inferred** (the tag mechanism would be unnecessary otherwise). The latch within a retrace and the timing of the 0x10d4 read-back against a draw: **unknown**. A swap pending for 300 or more retraces is forced by the retrace handler (**established**) ([pixel-paths.md](pixel-paths.md#pixel-buffer-swap-state-depth-and-stencil-by-burst-and-the-zoom-rectangle), [display](../display/README.md)).
- **Reset waits.** 0x100c pulse: 200 ms (the 0x16d form) or 1 s (the 0x200 form); widget control word then 100 ms; the microcode load follows a 2000 microsecond delay ([the reset store sequence](#the-reset-store-sequence), [kernel notes](../../software/kernel/kernel.md#odsyreset-order-of-operations)).

## Errata and driver workarounds

No silicon errata for BUZZ are published in the documents this repository holds ([published sources](../../references/documents/published-sources.md) names no errata list). The Library was searched for VPro and Odyssey errata, known problems and release notes and found none. The VPro Octane porting guide (007-4271-001) and the 12-bit architecture white paper (J13937) were read as text and name no errata, known-bug or workaround section. Release notes for the VPro graphics software, if held, would settle it; none is in the Library. What the software does to work around chip behaviour:

- **Near-plane and small-w guard.** The library ends the board's primitive when w changes sign or becomes small and finishes the primitive on the host with its own clipper; strip parity and ring slots are read back from the saved pipe state ([software-expectations.md](software-expectations.md#strip-parity-in-the-saved-pipe-state), [raster.md](raster.md#vertex-pre-clip-in-the-library)).
- **Type A stencil mask.** On a BUZZ type A board of revision 1 the library keeps a full stencil write mask whatever the application asked, because capability bit 0 is clear ([section 13](#13-v6-and-v8-against-v10-and-v12)).
- **Front and back together.** The library writes only front-left for `GL_FRONT_AND_BACK` in the 8,8,8,8 format unless the revision index is 2 or more or `GL_ODY_FRONTBACK_OCTBYTES` forces it ([software-expectations.md](software-expectations.md#front-and-back-buffers-together-on-a-type-b-board)).
- **Pixel transfers cut by type.** A transfer with flag bit 3 is cut into chunks ending on a multiple of 64 rows on type A and 128 rows on type B (kernel, [section 13](#13-v6-and-v8-against-v10-and-v12)).
- **Settle words.** The textport and library send the drain-wait and flush sequences after every primitive and before state changes that must not overtake one ([BUZZ.h](BUZZ.h)).
- **Reset forms.** The two 0x100c forms are chosen by a host chip identity field ([the reset store sequence](#the-reset-store-sequence)); the IRIX 6.5.7 standalone driver leaves the one-shot board-reset flag commented out because its source says it froze the system, and notes that the standalone build panics without its hardware sync ([section 10](#board-reset-control-0x100c-and-the-abort-register), [section 14](#14-the-raster-runs-behind-the-cpu-the-queue-and-the-host-write-fence)).
- **Stuck pipe.** The high-water handler's failure path turns credit flow off, and the 1500-tick FIFO timer ends in `odsyFifoTimeout` ("CFIFO timeout") ([section 1](#flow-control)).
- **Environment overrides the library reads.** `GL_ODY_FAST_CLEAR`, `GL_ODY_COPY_PIXELS`, `GL_ODY_REVB_SMALL_TILES_COPYPIXEL`, `GL_ODY_FRONTBACK_OCTBYTES`, `GL_VERTEX_PRECLIP` and its limits `GL_ODY_VERTEX_PRECLIP_W_LIMIT` and `GL_ODY_VERTEX_PRECLIP_MAG_LIMIT` ([section 13](#13-v6-and-v8-against-v10-and-v12), [raster.md](raster.md#vertex-pre-clip-in-the-library)). Why each exists is **unknown**: nothing shipped says.

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [Register map](#8-register-map-pass-7); the word fields are in [registers.md](registers.md) and the constants in [BUZZ.h](BUZZ.h) |
| reset values | [Reset values of drawing state](#reset-values-of-drawing-state) and [the reset store sequence](#the-reset-store-sequence) |
| bring-up sequence | [Bring-up sequence](#bring-up-sequence) |
| interrupts | [Interrupt sources, routing and the handlers](#6-interrupt-sources-routing-and-the-handlers-not-covered-earlier) |
| DMA and descriptor formats | [Pixel transfer headers](pixel-paths.md#the-header) and [the rectangle write by DMA](rectangle-write.md#by-dma); the engine and its completion tag are in [../dma/README.md](../dma/README.md) |
| byte order | [Byte order of 64-bit stores to the FIFO ports](#12-byte-order-of-64-bit-stores-to-the-fifo-ports) |
| error behaviour | [Error behaviour](#error-behaviour) |
| timing and ordering | [Timing and ordering](#timing-and-ordering) |
| revision differences | [V6 and V8 against V10 and V12](#13-v6-and-v8-against-v10-and-v12) |
| software expectations | [software-expectations.md](software-expectations.md), [words.md](words.md) and [tokens.md](tokens.md) |
| pixel formats and arithmetic | [numeric-formats.md](numeric-formats.md), [raster-reference.md](raster-reference.md) and [pixel-paths.md](pixel-paths.md) |
| algorithms | [Transform microcode](../../software/ucode/buzz_isa.md#summary), [raster rules](raster.md#rules) and [rectangle fills](rectangle-write.md) |
| errata and driver workarounds | [Errata and driver workarounds](#errata-and-driver-workarounds) |
| board wiring | [Crossbar widget identity](#crossbar-widget-identity-referencescodelinux) and [where the board sits: widget numbers and interrupt routing](../board/widget-placement.md); the interrupt path out of BUZZ is [section 6](#6-interrupt-sources-routing-and-the-handlers-not-covered-earlier). No pin-level wiring of the ASIC is held: Linux has no VPro driver beyond the widget header |

Checklist: complete

## Used by

- [Firmware and standalone images](../../software/firmware/firmware-images.md)
- [Kernel driver functions, one entry each](../../software/kernel/driver-functions.md)
- [Kernel driver notes](../../software/kernel/kernel.md)
- [Public GL entry points and the command words their senders emit](../../software/opengl/gl-entry-points.md)
- [Odyssey driver routines of `libGLcore.so`, read one by one](../../software/opengl/libglcore-odyssey-reads.md)
- [OpenGL core and X module notes](../../software/opengl/opengl.md)
- [BUZZ microcode: word format, loading and dispatch](../../software/ucode/buzz_isa.md)
- [BUZZ microcode: routine map](../../software/ucode/buzz_routines.md)
- [buzz_ucode: the microcode array in the kernel driver](../../software/ucode/buzz_ucode.md)
- [VPro tool functions, one entry each](../../software/userland/vpro-tool-functions.md)
