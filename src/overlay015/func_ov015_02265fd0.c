#include "game/ov015_shared.h"
#include "game/scene2d.h"

typedef struct {
    int x;
    int y;
} Vec2;

extern Ov015_0226b9c4 data_ov015_0226b9c4;
extern int func_0201c010(void *arg0, void *arg1, Vec2 *arg2, int arg3, int arg4, int arg5, int arg6, int arg7, int arg8, int arg9, int arg10, int arg11);
extern u32 CellAnimation_GetFrame(CellAnimation *sprite);
extern int func_02013010(void);

void func_ov015_02265fd0(int value, int y) {
    Ov015_0226b9c4 *work = &data_ov015_0226b9c4;
    CellAnimation *sprite;
    u8 saved;
    Vec2 pos;

    pos.x = (value * 86 / 255 + 0x99) << 12;
    pos.y = (y + 8) << 12;
    saved = work->unk6C;
    sprite = work->unk8;
    func_0201c010((void *)2, sprite->cell, &pos, 0, 0, 0, 0x11, 0, 0x80, 0, 0, 0);
    if (CellAnimation_GetFrame(sprite) != func_02013010() * 5) {
        CellAnimation_SetActive(sprite, 1);
    } else {
        CellAnimation_SetActive(sprite, 0);
    }
    NNS_G2dTickCellAnimation(work->unk8, 0x1000);
    work->unk6C = saved;
}
