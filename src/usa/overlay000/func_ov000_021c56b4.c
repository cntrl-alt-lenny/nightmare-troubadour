#include "../game/main_shared.h"
#include "../game/ov000_shared.h"
#include "../game/scene2d.h"
#include "../game/sprite_cell.h"

extern Sprite *func_0201be68(int engine, const SpriteCell *cell, const int *position, unsigned short affine, int doubleSize, const SpriteMatrix *matrix, int order, int priority, int pictureOffset, int paletteOffset, int mode, int mosaic);

void func_ov000_021c56b4(Ov000_021c7a10 *arg0, int engine, int x, int y, int arg4, int frame) {
    int pos[2];

    pos[0] = x << 12;
    pos[1] = y << 12;
    CellAnimation_SetFrame(arg0->unk10, frame);
    func_0201be68(engine, arg0->unk10->currentCell, pos, 0, 0, 0, arg4 + 8, arg4, arg0->unk4, arg0->unk0 << 9, 0, 0);
}
