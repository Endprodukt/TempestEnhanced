/* tubes.h - Duncan Brown's Tempest Tubes: its 16 wells, made from revision 3.
 *
 * Only the bytes Tubes changed are part of this project (shipped with
 * permission); the rest comes from the owner's own ROMs. rom/tubes.c is
 * written by tools/tubes.py.
 */
#ifndef TP_TUBES_H
#define TP_TUBES_H

#include "rom/romset.h"

#include <stdint.h>

/* The CRC32 of Tubes' wells, TP_WELLS_SIZE bytes from TP_WELLS_ADDR. */
extern const uint32_t tp_tubes_crc;

/* Tubes' wells into out (TP_WELLS_SIZE bytes) from revision 3's prog (9000-DFFF). */
void tp_tubes_build(uint8_t *out, const uint8_t *prog);

#endif
