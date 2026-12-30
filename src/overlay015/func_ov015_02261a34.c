#include "game/main_shared.h"
#include "game/ov015_shared.h"
#include "game/scene2d.h"
#include "game/sprite_cell.h"

extern Sprite *func_0201c010(int engine, const SpriteCell *cell, const int *position, unsigned short affine, int doubleSize, const SpriteMatrix *matrix, int order, int priority, int pictureOffset, int paletteOffset, int mode, int mosaic);

void func_ov015_02261a34(int x, int y, int frame) {
    CellAnimation *sprite = data_ov015_0226a4a8.unk30;
    int position[2];

    CellAnimation_SetFrame(sprite, frame + 10);
    position[0] = x << 12;
    position[1] = y << 12;
    func_0201c010(1, sprite->currentCell, position, 0, 0, 0, 0x10, 0, 0x80, 0, 0, 0);
}
