#!/usr/bin/env python3
"""cax2026.py - write src/rom/cax2026.c: Tempest CAX 2026 v1.2 as a patch on revision 3.

  python -I tools/cax2026.py TEMPEST_ZIP CAX_DIR > src/rom/cax2026.c

TEMPEST_ZIP is MAME's tempest.zip (revision 3, its 2K chips in tempest3/ or at
the top); CAX_DIR holds the ten 2K program chips of github.com/shupac800/
tempest-cax-2026 (v1.2). The patch holds only David Shuman's bytes, shipped
with his permission: what CAX moved from elsewhere in the program is copied
from the owner's own ROMs at start-up, and every byte CAX left alone stays.
"""
import os, sys, zipfile, zlib

CHIPS = ["136002-113.d1", "136002-114.e1", "136002-115.f1", "136002-316.h1", "136002-217.j1",
         "136002-118.k1", "136002-119.lm1", "136002-120.mn1", "136002-121.p1", "136002-222.r1"]
MIN_COPY = 6     # a moved stretch this long or longer is copied from revision 3
MERGE = 8        # changed bytes this close together are looked at as one stretch

def main():
    z = zipfile.ZipFile(sys.argv[1])
    names = {}
    for n in z.namelist():
        names.setdefault(os.path.basename(n), n)
    orig = b"".join(z.read(names[c]) for c in CHIPS)
    cax = b"".join(open(os.path.join(sys.argv[2], c), "rb").read() for c in CHIPS)
    assert len(orig) == len(cax) == 0x5000
    assert zlib.crc32(orig) == zlib.crc32(b"".join(z.read(names[c]) for c in CHIPS))

    diff = [i for i in range(len(orig)) if orig[i] != cax[i]]
    runs, start, last = [], None, None
    for i in diff:
        if start is None or i > last + MERGE:
            if start is not None: runs.append((start, last + 1))
            start = i
        last = i
    runs.append((start, last + 1))

    ops, lit = [], bytearray()
    def literal(a, b):
        ops.append((a, b - a, -(len(lit) + 1))); lit.extend(cax[a:b])
    for a, b in runs:
        i = a
        while i < b:
            best, src, n = 0, -1, MIN_COPY
            while i + n <= b and n <= 255:     # a longer match holds the shorter one: grow it
                k = orig.find(cax[i:i + n])
                if k < 0: break
                best, src, n = n, k, n + 1
            if best:
                if src != i: ops.append((i, best, src))
                i += best
                continue
            if cax[i] == orig[i]: i += 1; continue
            j = i + 1                          # up to the next unchanged byte or moved stretch
            while j < b and cax[j] != orig[j] and (j + MIN_COPY > b or orig.find(cax[j:j + MIN_COPY]) < 0): j += 1
            literal(i, j); i = j

    out = bytearray(orig)
    for at, n, frm in ops:
        out[at:at + n] = orig[frm:frm + n] if frm >= 0 else lit[-frm - 1:-frm - 1 + n]
    assert bytes(out) == cax, "the patch does not give CAX"

    w = sys.stdout.write
    w("/* cax2026.c - written by tools/cax2026.py, do not edit.\n *\n")
    w(" * David Shuman's Tempest CAX 2026 v1.2 (github.com/shupac800/tempest-cax-2026)\n")
    w(" * as a patch on revision 3, shipped with his permission. It holds only his bytes:\n")
    w(" * what CAX moved within the program is copied from the owner's ROMs. */\n")
    w('#include "rom/cax2026.h"\n\n#include <string.h>\n\n')
    w("const uint32_t tp_cax2026_crc = 0x%08x;\n\n" % zlib.crc32(cax))
    w("static const uint8_t LIT[%d] = {" % len(lit))
    for k, v in enumerate(lit):
        w(("\n    " if k % 16 == 0 else " ") + "0x%02x," % v)
    w("\n};\n\n/* at, length, from: from >= 0 copies revision 3's bytes there, else LIT[-from-1] */\n")
    w("static const struct { uint16_t at, len; int32_t from; } OPS[%d] = {\n" % len(ops))
    for at, n, frm in ops:
        w("    { 0x%04x, %3d, %6d },\n" % (at, n, frm))
    w("};\n\nvoid tp_cax2026_build(uint8_t *out, const uint8_t *prog)\n{\n")
    w("    memcpy(out, prog, 0x5000);\n")
    w("    for (unsigned i = 0; i < sizeof OPS / sizeof OPS[0]; i++)\n")
    w("        memcpy(out + OPS[i].at, OPS[i].from >= 0 ? prog + OPS[i].from : LIT + (-OPS[i].from - 1), OPS[i].len);\n")
    w("}\n")
    sys.stderr.write("%d bytes changed, %d ops, %d bytes of Shuman's own, %d copied from revision 3\n"
                     % (len(diff), len(ops), len(lit), sum(n for _, n, f in ops if f >= 0)))

main()
