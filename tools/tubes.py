#!/usr/bin/env python3
"""tubes.py - write src/rom/tubes.c: Tempest Tubes' wells as a patch on revision 3.

  python -I tools/tubes.py TEMPEST_ZIP > src/rom/tubes.c

TEMPEST_ZIP is MAME's merged tempest.zip, holding temptube/tube-118.k1 (Tempest
Tubes' K1 chip) and revision 3's 136002-118.k1. Tubes changes only the wells'
table (B97C-BCFB, 896 bytes); the patch holds only the bytes it changed,
shipped with permission. The bytes Tubes left as they were come from the
owner's ROMs at start-up.
"""
import os, sys, zipfile, zlib

WELLS, SIZE, K1 = 0xb97c, 896, 0xb800

def main():
    z = zipfile.ZipFile(sys.argv[1])
    names = {}
    for n in z.namelist():
        names.setdefault(os.path.basename(n), n)
    tube, orig = z.read(names["tube-118.k1"]), z.read(names["136002-118.k1"])
    assert zlib.crc32(tube) == 0xcefb03f0 and zlib.crc32(orig) == 0xbeb352ab
    assert all(tube[i] == orig[i] for i in range(0x800) if not WELLS - K1 <= i < WELLS - K1 + SIZE)
    t, o = tube[WELLS - K1:WELLS - K1 + SIZE], orig[WELLS - K1:WELLS - K1 + SIZE]

    ops, lit, i = [], bytearray(), 0
    while i < SIZE:
        if t[i] == o[i]: i += 1; continue
        j = i
        while j < SIZE and t[j] != o[j]: j += 1
        ops.append((i, j - i, len(lit))); lit.extend(t[i:j]); i = j

    out = bytearray(o)
    for at, n, frm in ops: out[at:at + n] = lit[frm:frm + n]
    assert bytes(out) == t, "the patch does not give Tubes' wells"

    w = sys.stdout.write
    w("/* tubes.c - written by tools/tubes.py, do not edit.\n *\n")
    w(" * Duncan Brown's Tempest Tubes: its 16 wells (B97C-BCFB in K1) as a patch on\n")
    w(" * revision 3, shipped with permission. It holds only the bytes Tubes changed. */\n")
    w('#include "rom/tubes.h"\n\n#include <string.h>\n\n')
    w("const uint32_t tp_tubes_crc = 0x%08x;\n\n" % zlib.crc32(t))
    w("static const uint8_t LIT[%d] = {" % len(lit))
    for k, v in enumerate(lit):
        w(("\n    " if k % 16 == 0 else " ") + "0x%02x," % v)
    w("\n};\n\n/* at (from B97C), length, from (in LIT) */\n")
    w("static const struct { uint16_t at, len, from; } OPS[%d] = {\n" % len(ops))
    for at, n, frm in ops:
        w("    { 0x%03x, %3d, %3d },\n" % (at, n, frm))
    w("};\n\nvoid tp_tubes_build(uint8_t *out, const uint8_t *prog)\n{\n")
    w("    memcpy(out, prog + (TP_WELLS_ADDR - 0x9000), TP_WELLS_SIZE);\n")
    w("    for (unsigned i = 0; i < sizeof OPS / sizeof OPS[0]; i++)\n")
    w("        memcpy(out + OPS[i].at, LIT + OPS[i].from, OPS[i].len);\n")
    w("}\n")
    sys.stderr.write("%d of %d bytes changed, %d ops\n" % (len(lit), SIZE, len(ops)))

main()
