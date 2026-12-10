#!/usr/bin/env python3
"""List the command words that shipped binaries hold as constants, grouped by id and COUNT.

    retools/tools/re-run python3 tools/command_word_scan.py [--class1] BINARY...

Finds every 32-bit constant that looks like a BUZZ command word, in two places: aligned words
of non-executable sections (tables), and lui/ori pairs in code (an ori of the same register
within six instructions of the lui). A word is class 1 (0x0001xxxx), the attribute form
(bit 23 set, bits 15:14 both set, top byte 0x80 or 0xc0 to 0xcf) or the block form (bit 23 set,
bits 15:14 = 10, top byte 0x80 to 0x9f or 0xc0 to 0xdf). Prints one line per distinct
(form, id, COUNT, top byte) with the number of sites and the first address, then the COUNT values
seen and the attribute ids that never occur. Class-1 lines are printed only with --class1: any
lui 1 / ori pair matches, so the list holds address offsets as well as words (see buzz/README.md). What the shipped code builds at run time from other values is
not seen: a hit says a constant exists, a miss says no constant does.
"""
import struct
import sys
from collections import defaultdict

from elftools.elf.elffile import ELFFile


def form(w):
    if w >> 16 == 1:
        return "class1"
    top = w >> 24
    if (w & 0x00C0C000) == 0x0080C000 and (top == 0x80 or 0xC0 <= top <= 0xCF):
        return "attr"
    # block form: bit 23 set, bits 15:14 = 10, top byte 0x80 to 0x9f or 0xc0 to 0xdf (0x8f80a944, 0x9080bdc8)
    if (w & 0x00C0C000) == 0x00808000 and (0x80 <= top <= 0x9F or 0xC0 <= top <= 0xDF):
        return "block"
    return None


def scan(path, hits):
    elf = ELFFile(open(path, "rb"))
    big = elf.little_endian is False
    fmt = ">I" if big else "<I"
    for sec in elf.iter_sections():
        if not sec["sh_size"] or sec["sh_type"] != "SHT_PROGBITS":
            continue
        data, base = sec.data(), sec["sh_addr"]
        words = [struct.unpack_from(fmt, data, i)[0] for i in range(0, len(data) - 3, 4)]
        if sec["sh_flags"] & 4:
            for i, w in enumerate(words):
                if w >> 26 == 0x0F:                      # lui rt, hi
                    rt, hi = (w >> 16) & 31, w & 0xFFFF
                    for j in range(i + 1, min(i + 7, len(words))):
                        o = words[j]
                        if o >> 26 == 0x0D and (o >> 21) & 31 == rt:   # ori rt', rt, lo
                            c = hi << 16 | (o & 0xFFFF)
                            if form(c):
                                hits[c].append("%s %s:%#x" % ("code", path.rsplit("/", 1)[-1], base + 4 * i))
        else:
            for i, w in enumerate(words):
                if form(w):
                    hits[w].append("%s %s:%#x" % (sec.name, path.rsplit("/", 1)[-1], base + 4 * i))


def main():
    hits = defaultdict(list)
    show1 = "--class1" in sys.argv
    for p in [a for a in sys.argv[1:] if a != "--class1"]:
        scan(p, hits)
    groups = defaultdict(list)
    for w, sites in hits.items():
        groups[(form(w), w & 0x3FF, (w >> 10) & 15, w >> 24)].append((w, sites))
    for k in sorted(groups):
        if k[0] == "class1" and not show1:
            continue
        n = sum(len(s) for _, s in groups[k])
        w, sites = groups[k][0]
        print("%-6s id %#05x count %2d top %#04x  %#010x  %d sites, first %s" % (k + (w, n, sites[0])))
    counts = {k[2] for k in groups if k[0] != "class1" or show1}
    print("COUNT values seen (either form):", sorted(counts))
    ids = {k[1] for k in groups if k[0] == "attr"}
    print("attribute ids never seen:", " ".join("%#x" % i for i in range(0x40) if i not in ids))


if __name__ == "__main__":
    main()
