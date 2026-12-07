#ifndef TETRIS_ASSETS_H
#define TETRIS_ASSETS_H
#include <stdint.h>
#include "include/hub75.h"

/* One reusable 3x3 block asset. CHROMA_COLOR pixels receive the piece color;
 * the literal highlight and shadow colors are preserved by draw_asset_chroma. */
#define BloqueBase_W 3
#define BloqueBase_H 3
static const uint16_t BloqueBase[9] = {
    CHROMA_COLOR, CHROMA_COLOR, CHROMA_COLOR,
    CHROMA_COLOR, 0xFFF,        0x444,
    CHROMA_COLOR, 0x444,        0x444,
};

#endif
