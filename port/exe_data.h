/* Runtime .data loader from the user's original 1997 LVNS3.EXE. */
#ifndef LVNS3_PORT_EXE_DATA_H
#define LVNS3_PORT_EXE_DATA_H

#include <stddef.h>
#include <stdint.h>

extern uint8_t g_music_to_track[36];

/* The game's own mouse pointer (resource "MAX_CURSOR"), 32x32, 1 bpp, rows top
 * to bottom, leftmost pixel in bit 7. AND 0 = opaque (XOR 0 black, 1 white). */
typedef struct ExeCursor {
    int     valid;
    int     hot_x, hot_y;
    uint8_t xor_bits[32 * 4];
    uint8_t and_bits[32 * 4];
} ExeCursor;
extern ExeCursor g_exe_cursor;

/* Load and relocate all .data tables from the 206,336-byte 1997 LVNS3.EXE
 * (SHA-1 d0af21cf49baa831759d46c77cc412c186228e4b).
 * Returns 0 on success, non-zero with a human-readable error in errbuf. */
int exe_data_load(const uint8_t *exe, size_t len, char *errbuf, size_t errlen);

#endif /* LVNS3_PORT_EXE_DATA_H */
