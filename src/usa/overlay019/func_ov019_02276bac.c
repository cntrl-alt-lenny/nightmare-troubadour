#include "../game/main_shared.h"
#include "../game/scene2d.h"
#include "../game/sprite_cell.h"
#include "../game/ov019_shared.h"

extern Sprite *func_0201be68(int engine, const SpriteCell *cell, const int *position, unsigned short affine, int doubleSize, const SpriteMatrix *matrix, int order, int priority, int pictureOffset, int paletteOffset, int mode, int mosaic);

void func_ov019_02276bac(Ov019_0225fd68 *arg0, int engine, int x, int y, int arg4, int frame) {
    int pos[2];

    pos[0] = x << 12;
    pos[1] = y << 12;
    CellAnimation_SetFrame(arg0->unk10[8], frame);
    func_0201be68(engine, arg0->unk10[8]->currentCell, pos, 0, 0, 0, arg4 + 8, arg4, arg0->unk4, arg0->unk0 << 9, 0, 0);
}
