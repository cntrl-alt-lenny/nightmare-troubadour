#include "game/graphics_file.h"
#include "game/ov015_shared.h"

typedef struct {
    u32 rows[8];
} Tile;

extern Ov015_0226ba38 data_ov015_0226ba38;

int func_ov015_02266284(int x, int y) {
    Ov015_0226ba38 *image = &data_ov015_0226ba38;

    if (image->unk8_1) {
        u8 *pixels = (u8 *)GraphicsFile_GetBackgroundTiles(image->file);
        int stride = image->width * 8;

        return *(x + (pixels + stride * y));
    }
    switch (image->unk8_0) {
    case 0: {
        Tile *tile = (Tile *)GraphicsFile_GetBackgroundTiles(image->file);
        int column = x & 7;

        tile += image->width * (y >> 3) + (x >> 3);
        return (tile->rows[y & 7] >> (column * 4)) & 0xf;
    }
    case 1:
        break;
    }
    return 0;
}
