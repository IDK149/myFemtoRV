#ifndef TETRIS_ASSETS_H
#define TETRIS_ASSETS_H
#include <stdint.h>

/* One 3x3 block template shared by every Tetris piece.
 * 0 = transparent, 1 = base, 2 = highlight, 3 = shadow. */
#define BloqueBase_W 3
#define BloqueBase_H 3
static const uint8_t BloqueBase[9] = {
    1, 1, 1,
    1, 2, 3,
    1, 3, 3,
};

#endif
