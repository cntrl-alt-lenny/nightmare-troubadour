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
} SpriteCell;

typedef struct {
    void *file;
    SpriteCell *cells;
    char *map;
    u32 tileOffset;
    s16 paletteOffset;
    char pad12[2];
    u16 layer : 4;
    u16 unk14_4 : 1;
    u16 unk14_5 : 2;
    u16 unk14_7 : 2;
    u16 largePalette : 1;
    u16 priority : 2;
    u16 shapeSize : 4;
    u16 unk16;
    u32 x : 7;
    u32 y : 7;
    u32 unk18_14 : 10;
    u32 objectMode : 2;
    u32 unk18_26 : 6;
} GraphicsLoadRequest;

typedef struct {
    u32 y : 8;
    u32 affineMode : 2;
    u32 objectMode : 2;
    u32 mosaic : 1;
    u32 largePalette : 1;
    u32 shape : 2;
    u32 x : 9;
    u32 unk0_25 : 3;
    u32 flipX : 1;
    u32 flipY : 1;
    u32 size : 2;
    u32 tile : 10;
    u32 priority : 2;
    u32 palette : 4;
    u32 affine : 16;
} Sprite;

extern Sprite *func_020060f0(int engine, int order);
extern int func_0201b89c(GraphicsLoadRequest *load);

static inline int GetEngine(GraphicsLoadRequest *load) {
    switch (load->layer) {
    case 4:
        return 1;
    case 9:
        return 2;
    }
    return 0;
}

Sprite *func_0201aa54(GraphicsLoadRequest *load, int index, int x, int y, int order) {
    Sprite *sprite;
    SpriteCell *cell = &load->cells[index];

    sprite = func_020060f0(GetEngine(load), order);
    sprite->x = x;
    sprite->y = y;
    sprite->affineMode = cell->affineMode;
    sprite->objectMode = load->objectMode ? load->objectMode : cell->objectMode;
    sprite->mosaic = cell->mosaic;
    sprite->largePalette = load->unk14_5 & 1;
    sprite->shape = (load->shapeSize & 0xc) >> 2;
    sprite->size = load->shapeSize & 3;
    sprite->flipX = cell->flipX;
    sprite->flipY = cell->flipY;
    sprite->tile = (cell->tile + (load->tileOffset >> 5)) >> func_0201b89c(load);
    sprite->priority = load->priority;
    sprite->palette = cell->palette + (load->paletteOffset >> 5);
    return sprite;
}
