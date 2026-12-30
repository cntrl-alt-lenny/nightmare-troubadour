#include "../game/main_shared.h"
#include "../game/sprite_cell.h"
#include "../game/scene2d.h"
#include "../game/ov000_story.h"

typedef unsigned short u16;
typedef unsigned int u32;

extern Sprite *func_0201be68(int engine, const SpriteCell *cell, const int *position, unsigned short affine, int doubleSize, const SpriteMatrix *matrix, int order, int priority, int pictureOffset, int paletteOffset, int mode, int mosaic);

void func_ov000_021bf540(Portrait *portrait) {
    int position[2];
    int first;
    int i;

    if (!portrait->shown) {
        return;
    }
    first = portrait->expression * PARTS;
    position[0] = portrait->x + 0x80000;
    position[1] = portrait->y + 0x60000;
    for (i = first; i < first + PARTS; i++) {
        if (portrait->sprites[i] != 0) {
            func_0201be68(2, portrait->sprites[i]->currentCell, position, (u16)i, 0, 0, portrait->order, portrait->priority, portrait->pictureOffset, portrait->paletteOffset, 0, 0);
        }
    }
}
