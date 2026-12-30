#include "../game/main_shared.h"
#include "../game/scene2d.h"
#include "../game/sprite_cell.h"

typedef struct {
    Main_0201c010 unk0[5];
} Vec2Table;

typedef struct {
    u8 unk0[5];
} ByteTable;

extern const Vec2Table data_ov016_0227dc48;
extern const ByteTable data_ov016_0227d3c4;
extern CellAnimation *data_ov016_0227e610[];
extern Sprite *func_0201be20(int engine, const SpriteCell *cell, const int *position, unsigned short affine, int doubleSize, const SpriteMatrix *matrix, int order, int priority, int pictureOffset, int paletteOffset, int mode, int mosaic);

void func_ov016_02277318(int kind, int a, int b, int c) {
    CellAnimation *sprite = data_ov016_0227e610[kind];
    Vec2Table sizes = data_ov016_0227dc48;
    ByteTable values = data_ov016_0227d3c4;
    Main_0201c010 *size = &sizes.unk0[kind];
    int position[2];

    CellAnimation_SetFrame(sprite, c);
    position[0] = a << 12;
    position[1] = b << 12;
    func_0201be20(1, sprite->currentCell, position, 0, 0, 0, values.unk0[kind], 0, size->x, size->y, 0, 0);
}
