/* cax2026.h - David Shuman's Tempest CAX 2026 v1.2 (github.com/shupac800/
 * tempest-cax-2026), made from revision 3's program.
 *
 * Only his bytes are part of this project (shipped with his permission);
 * the rest, what CAX moved within the program among it, comes from the
 * owner's own ROMs. rom/cax2026.c is written by tools/cax2026.py.
 */
#ifndef TP_CAX2026_H
#define TP_CAX2026_H

#include <stdint.h>

/* The CRC32 of the 0x5000 bytes CAX's ten program chips hold, 9000-DFFF. */
extern const uint32_t tp_cax2026_crc;

/* CAX's program into out (0x5000 bytes) from revision 3's prog (9000-DFFF). */
void tp_cax2026_build(uint8_t *out, const uint8_t *prog);

#endif
