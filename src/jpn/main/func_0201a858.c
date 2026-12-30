#include "../game/background_load.h"
#include "../game/sprite_cell.h"
typedef short s16;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 tile;
    u16 unk2_0 : 5;
    u16 flipX : 1;
    u16 flipY : 1;
    u16 affineMode : 2;
    u16 objectMode : 2;
    u16 mosaic : 1;
    u16 palette : 4;
} PackedSprite;

extern Sprite *func_02005fe8(int engine, int order);
extern int func_0201b6a0(GraphicsLoadRequest *load);

static inline int GetEngine(GraphicsLoadRequest *load) {
    switch (load->layer) {
    case 4:
        return 1;
    case 9:
        return 2;
    }
    return 0;
}

Sprite *func_0201a858(GraphicsLoadRequest *load, int index, int x, int y, int order) {
    Sprite *sprite;
    PackedSprite *cell = &((PackedSprite *)load->spriteData)[index];

    sprite = func_02005fe8(GetEngine(load), order);
    sprite->x = x;
    sprite->y = y;
    sprite->affineMode = cell->affineMode;
    sprite->mode = load->objectMode ? load->objectMode : cell->objectMode;
    sprite->mosaic = cell->mosaic;
    sprite->largePalette = load->format & 1;
    sprite->shape = (load->unk14 & 0xc) >> 2;
    sprite->size = load->unk14 & 3;
    sprite->flipX = cell->flipX;
    sprite->flipY = cell->flipY;
    sprite->tile = (cell->tile + ((unsigned int)load->tileOffset >> 5)) >> func_0201b6a0(load);
    sprite->priority = load->priority;
    sprite->palette = cell->palette + (load->paletteOffset >> 5);
    return sprite;
}
