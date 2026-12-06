/* patch.h - the program the machine runs, made from the owner's ROMs.
 *
 * The ROM files are never changed: the program image is built in memory
 * at start-up and patched there.
 *
 * Programs:
 *   TP_PROG_ORIGINAL  Atari's revision 3
 *   TP_PROG_CAX       David Shuman's Tempest CAX 2026 v1.2 (purple levels
 *                     97-112, seven-digit scores, start on any level, the
 *                     level in the high score table), from Dave Plummer's
 *                     idea; made from revision 3 (rom/cax2026.h)
 *
 * Patched in both:
 *   - Atari's copy protection: four traps that act when a check of the
 *     ATARI copyright, its picture or the POKEYs has failed (ALDISP ZQATLI
 *     and ZQPOKS, ALEXEC ZQAT4C, ALWELG ZQVAVG: a short frame timer from
 *     level 11, a broken stack from 14, decimal mode from 20, a score
 *     byte counted up from 170000). Revision 3 as it is passes all checks;
 *     any change to the checked bytes would set them off. Each is taken
 *     out where it acts, with an instruction of the same cycles, so
 *     revision 3 keeps the cabinet's timing exactly.
 * Patched in CAX 2026 (its own bugs):
 *   - player 2's millions digit of the start bonus went to player 1's
 *     second digit: the bonus is added at 0750+PLAYUP, the scores' seventh
 *     digits are at 0750 and 0753
 *   - the flippers' wrong angles on the straight-line well (level 9 and
 *     every 16th after): CAX put its table of level colours (8 bytes) over
 *     that well's line angles; the table goes to free ROM
 *   - level numbers from 200 on read 1xx (the display takes off 100 once
 *     and draws a 1) and level 256 read 0: the hundreds now 1 or 2, the
 *     level held at 255
 */
#ifndef TP_PATCH_H
#define TP_PATCH_H

#include "rom/romset.h"

#include <stdint.h>

enum { TP_PROG_ORIGINAL = 0, TP_PROG_CAX = 1 };

/* The wells, in blocks of 16 levels (Tempest Tubes' shapes need its chip):
 * classic only (the factory's), classic 1-16 then Tubes 17-32 and so on,
 * Tubes only, Tubes 1-16 then classic 17-32 and so on. */
enum { TP_WELLS_CLASSIC = 0, TP_WELLS_CLASSIC_FIRST, TP_WELLS_TUBES, TP_WELLS_TUBES_FIRST, TP_WELLS_MODES };

/* The program 9000-DFFF into out (0x5000 bytes), patched; its classic
 * wells (TP_WELLS_SIZE bytes, as at TP_WELLS_ADDR) into classic. Falls back
 * to the original when CAX could not be made. Returns the program
 * built. */
int tp_patch_build(uint8_t *out, uint8_t *classic, const tp_romset *rs, int program);

#endif
