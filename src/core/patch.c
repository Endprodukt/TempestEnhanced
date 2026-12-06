/* patch.c - see patch.h. Addresses from Atari's source (upstream/, the
 * load map ALEXEC.MAP) and the CAX 2026 chips. */
#include "core/patch.h"

#include <string.h>

typedef struct patch {
    uint16_t    addr;
    uint8_t     n;
    uint8_t     before[24];     /* what must stand there (checked) */
    uint8_t     after[24];
} patch;

/* The copy protection's four traps, each made harmless where it acts: a
 * write turned into a read of the same place (or SED into NOP), the same
 * cycles. The checks still run as they did, so an untouched revision 3
 * keeps the cabinet's timing to the cycle. */
static const patch PROTECTION[] = {
    /* ZQVAVG: INC 0,X (a score byte) -> LDA 0,X */
    { 0xa591, 2, { 0xf6, 0x00 }, { 0xb5, 0x00 } },
    /* ZQATLI: STA FRTIMR (a frame timer of 7A) -> LDA FRTIMR */
    { 0xb563, 2, { 0x85, 0x53 }, { 0xa5, 0x53 } },
    /* ZQPOKS: STA 01FF (the top of the stack) -> LDA 01FF */
    { 0xb7e1, 3, { 0x8d, 0xff, 0x01 }, { 0xad, 0xff, 0x01 } },
    /* ZQAT4C: SED (decimal mode in play) -> NOP */
    { 0xc900, 1, { 0xf8 }, { 0xea } },
};

/* CAX 2026's own bugs. Free ROM: C8A6-C8D1 (jumped over at C8A3),
 * DD2C-DD40 (after its spiker helper). */
static const patch CAX_FIXES[] = {
    /* the level colours' table: read from C8A6 (copied there) */
    { 0xc4f6, 3, { 0xbc, 0xfb, 0xbb }, { 0xbc, 0xa6, 0xc8 } },
    /* the start bonus' millions: Y = 0 or 3 (C8AE), not PLAYUP */
    { 0xdc7e, 6, { 0xa5, 0x2c, 0xf0, 0x0b, 0xa4, 0x3d }, { 0x20, 0xae, 0xc8, 0xf0, 0x0a, 0xea } },
    { 0xc8ae, 9, { 0 }, { 0xa4, 0x3d, 0xf0, 0x02, 0xa0, 0x03, 0xa5, 0x2c, 0x60 } },
    /* the hundreds (C8B7: A = level 100-255 -> A = the rest, X = 1 or 2),
     * their digits' pictures (C8C4: the vector ROM's JSRLs of 1 and 2) */
    { 0xc8b7, 15, { 0 }, { 0xa2, 0x01, 0xc9, 0xc8, 0x90, 0x03, 0xe8, 0xe9, 0x64, 0x38, 0xe9, 0x64, 0x60, 0xb6, 0xba } },
    /* the level on the playfield: the hundreds' JSRL into the vector RAM's
     * template (DD2C) */
    { 0xdaae, 3, { 0xa9, 0xb6, 0x8d }, { 0x4c, 0x2c, 0xdd } },
    { 0xdd2c, 18, { 0 }, { 0x8a, 0x20, 0xb7, 0xc8, 0x48, 0xbd, 0xc3, 0xc8, 0x8d, 0xb0, 0x2f, 0x68, 0x20, 0xf5, 0xaa,
                           0x4c, 0xba, 0xda } },
    /* the level in the high score table and in the choice of level */
    { 0xdb4d, 10, { 0xe9, 0x64, 0x20, 0xf5, 0xaa, 0xa9, 0x01, 0x20, 0x1f, 0xdf },
                  { 0x20, 0xb7, 0xc8, 0x20, 0xf5, 0xaa, 0x8a, 0x20, 0x1f, 0xdf } },
    { 0xdcb7, 10, { 0xe9, 0x64, 0x20, 0xf5, 0xaa, 0xa9, 0x01, 0x20, 0x1f, 0xdf },
                  { 0x20, 0xb7, 0xc8, 0x20, 0xf5, 0xaa, 0x8a, 0x20, 0x1f, 0xdf } },
    /* the level counter held at 255 (it went on to 256, shown as 0) */
    { 0xc990, 2, { 0xc9, 0xff }, { 0xc9, 0xfe } },
};

#define AT(img, a) ((img) + ((a) - 0x9000))

static int apply(uint8_t *img, const patch *p)
{
    uint8_t *at = AT(img, p->addr);
    int zero_before = 1;
    for (int i = 0; i < p->n; i++) zero_before &= p->before[i] == 0;
    for (int i = 0; i < p->n; i++)
        if (at[i] != p->before[i] && !(zero_before && at[i] == 0)) return -1;     /* not the expected program */
    memcpy(at, p->after, p->n);
    return 0;
}

int tp_patch_build(uint8_t *out, uint8_t *classic, const tp_romset *rs, int program)
{
    if (program == TP_PROG_CAX && !rs->have_cax) program = TP_PROG_ORIGINAL;
    memcpy(out, program == TP_PROG_CAX ? rs->cax : rs->prog, 0x5000);
    if (program == TP_PROG_CAX) {
        /* the colour table to C8A6, the straight-line well's angles back */
        uint8_t *table = AT(out, 0xbbfb);
        int ok = AT(out, 0xc8a6)[0] == 0;
        if (ok) {
            memcpy(AT(out, 0xc8a6), table, 8);
            memcpy(table, AT(rs->prog, 0xbbfb), 8);
            for (unsigned i = 0; i < sizeof CAX_FIXES / sizeof CAX_FIXES[0]; i++)
                if (apply(out, &CAX_FIXES[i]) != 0) ok = 0;
        }
        if (!ok) {      /* not the v1.2 expected: the original instead */
            program = TP_PROG_ORIGINAL;
            memcpy(out, rs->prog, 0x5000);
        }
    }
    /* (CAX 2026 has the first already taken out: there it does not apply) */
    for (unsigned i = 0; i < sizeof PROTECTION / sizeof PROTECTION[0]; i++) apply(out, &PROTECTION[i]);
    memcpy(classic, AT(out, TP_WELLS_ADDR), TP_WELLS_SIZE);
    return program;
}
