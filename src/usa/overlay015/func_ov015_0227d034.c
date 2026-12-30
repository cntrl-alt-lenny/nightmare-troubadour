#include "../game/main_shared.h"
#include "../game/ov015_shared.h"
#include "../game/scene2d.h"
#include "../game/sprite_cell.h"

extern Sprite *func_0201be68(int engine, const SpriteCell *cell, const int *position, unsigned short affine, int doubleSize, const SpriteMatrix *matrix, int order, int priority, int pictureOffset, int paletteOffset, int mode, int mosaic);
extern u32 CellAnimation_GetFrame(CellAnimation *sprite);
extern int func_02012e50(void);

void func_ov015_0227d034(int value, int y) {
    Ov015_0226b9c4 *work = &data_ov015_02282834;
    CellAnimation *sprite;
    u8 saved;
    int pos[2];

    pos[0] = (value * 86 / 255 + 0x99) << 12;
    pos[1] = (y + 8) << 12;
    saved = work->unk6C;
    sprite = work->unk8;
    func_0201be68(2, sprite->currentCell, pos, 0, 0, 0, 0x11, 0, 0x80, 0, 0, 0);
    if (CellAnimation_GetFrame(sprite) != func_02012e50() * 5) {
        CellAnimation_SetActive(sprite, 1);
    } else {
        CellAnimation_SetActive(sprite, 0);
    }
    NNS_G2dTickCellAnimation(work->unk8, 0x1000);
    work->unk6C = saved;
}
