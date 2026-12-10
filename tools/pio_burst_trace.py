#!/usr/bin/env python3
"""Print the command words the N32 libGLcore pixel sender writes for a rectangle of host pixels.

    retools/tools/re-run python3 tools/pio_burst_trace.py WIDTH [ROWS [TAG]]

Runs SendPixelsAsUserPIO (0x0d9b9680, the routine behind the write path of devices/buzz/pixel-paths.md)
under Unicorn for ROWS rows (default 2) of WIDTH 4-byte pixels, word aligned and with no row skip (its
second argument is the total byte count, rows times row bytes), and prints every word it
stores to the command window (a doubleword store is shown as its two words), one line per word, with each run of pixel words collapsed to P<first>..P<last>
(source pixel index) so the burst boundaries read at a glance. TAG is the burst tag (default 0x11, the 8-bit-per-channel
colour tag). The header word 7 handed in is 0x1004c: format 0xc, type 2, four bytes a pixel. This is what
the shipped code sends, not what the board does with it.

Known flaw: when a row's remainder is 15 pixels (for example WIDTH 15 or 31) the code sends an
8-pixel piece first, and this tool prints only three of its eight words: the emulated core skips the
second pass of the unrolled loop at 0x0d9b9c30. The code counts eight (`li` 8 at 0x0d9b9d70 here;
`li t0,8` at 0x167ef60 and the copy loop 0x167ee08 to 0x167ee38 in the X module's `odyssey.so`). Every
other word of the stream is as the code sends it.
"""
import os
import struct
import sys

HERE = os.path.dirname(os.path.realpath(__file__))
sys.path.insert(0, os.path.join(HERE, "..", "retools", "tools"))
sys.path.insert(0, os.path.join(HERE, "..", "retools", "tools", "odsy"))
import mips_shim  # noqa: E402
from glcore_probe import Probe, CTX, STACK, DONE, ARGREGS, CTXSZ  # noqa: E402
from unicorn import Uc, UcError, UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS64  # noqa: E402
from unicorn import UC_HOOK_CODE, UC_HOOK_MEM_WRITE  # noqa: E402
from unicorn.mips_const import (UC_MIPS_REG_0, UC_MIPS_REG_GP, UC_MIPS_REG_PC, UC_MIPS_REG_RA,  # noqa: E402
                                UC_MIPS_REG_SP, UC_MIPS_REG_T9)

LIB = "root/builds/6.5.30-media/usr/gfx/arch/IP30ODSY32/libGLcore.so"
SEND, SIZE = 0x0D9B9680, 1948
REC, SRC = CTX + 0x30000, CTX + 0x31000


def trace(probe, width, rows, tag):
    mu = Uc(UC_ARCH_MIPS, UC_MODE_MIPS64 | UC_MODE_BIG_ENDIAN)
    for va, msz, data in probe.segs:
        lo, hi = va & ~0xFFF, (va + msz + 0xFFF) & ~0xFFF
        try:
            mu.mem_map(lo, hi - lo)
        except UcError:
            pass
        mu.mem_write(va, data)
    for lo, sz in ((0, 0x20000), (CTX, CTXSZ), (STACK - 0x10000, 0x20000), (DONE, 0x1000)):
        mu.mem_map(lo, sz)
    for k in range(probe.gotsym, len(probe.syms)):
        if probe.syms[k]["st_value"]:
            mu.mem_write(probe.got + 4 * (probe.loc + k - probe.gotsym), struct.pack(">I", probe.syms[k]["st_value"]))
    mu.mem_write(0x1010, struct.pack(">I", CTX))
    mu.mem_write(CTX + 0x9704, struct.pack(">I", 0x13C00 | tag))
    mu.mem_write(REC + 0x18, struct.pack(">I", width * 4))
    mu.mem_write(REC + 0x1C, struct.pack(">I", 0x1004C))
    mu.mem_write(SRC, b"".join(struct.pack(">I", 0xA0000000 + i) for i in range(width * rows)))
    mips_shim.install(mu, SEND, SEND + SIZE)
    out = []

    def on_write(mu, access, a, size, value, ud):
        if size in (4, 8) and 0x10000 <= a < 0x11000:
            for v in ((value & 0xFFFFFFFF,) if size == 4 else (value >> 32 & 0xFFFFFFFF, value & 0xFFFFFFFF)):
                out.append("P%d" % (v - 0xA0000000) if 0xA0000000 <= v < 0xA0010000 else "0x%08x" % v)

    def on_code(mu, a, size, ud):
        if a == DONE:
            mu.emu_stop()
        elif a != SEND and a in probe.names:
            mu.reg_write(UC_MIPS_REG_0 + 2, 0)
            mu.reg_write(UC_MIPS_REG_PC, mu.reg_read(UC_MIPS_REG_RA))

    mu.hook_add(UC_HOOK_MEM_WRITE, on_write)
    mu.hook_add(UC_HOOK_CODE, on_code, None, DONE, DONE + 4)
    for r in range(1, 32):
        mu.reg_write(UC_MIPS_REG_0 + r, 0)
    for r, v in zip(ARGREGS, (SRC, rows * width * 4, REC)):
        mu.reg_write(r, v)
    mu.reg_write(UC_MIPS_REG_GP, probe.gp)
    mu.reg_write(UC_MIPS_REG_SP, STACK)
    mu.reg_write(UC_MIPS_REG_T9, SEND)
    mu.reg_write(UC_MIPS_REG_RA, DONE)
    try:
        mu.emu_start(SEND, DONE, count=2000000)
    except UcError:
        if mu.reg_read(UC_MIPS_REG_PC) != 0:
            raise
    return out


def main():
    if len(sys.argv) < 2:
        sys.exit(__doc__)
    width = int(sys.argv[1], 0)
    rows = int(sys.argv[2], 0) if len(sys.argv) > 2 else 2
    tag = int(sys.argv[3], 0) if len(sys.argv) > 3 else 0x11
    probe = Probe(LIB, None)
    runs = []
    for w in trace(probe, width, rows, tag):
        if w[0] != "P":
            runs.append(w)
        elif runs and isinstance(runs[-1], list) and runs[-1][1] == int(w[1:]) - 1:
            runs[-1][1] += 1
        else:
            runs.append([int(w[1:]), int(w[1:])])
    print("\n".join(r if isinstance(r, str) else "P%d..P%d" % tuple(r) for r in runs))


if __name__ == "__main__":
    main()
