#include "game/main_shared.h"
#include "game/scene2d.h"

typedef struct {
    u32 unk0_0 : 3;
    u32 unk0_3 : 4;
    u32 unk0_7 : 9;
    u32 unk0_16 : 9;
    u32 unk0_25 : 7;
    char pad4[2];
    u8 unk6;
    u8 unk7;
} Item;

extern CellAnimation *data_ov017_022607f0[];

extern void G2d_ApplyCellFrame(CellAnimation *sprite, int frame);
extern int func_0201c010(void *arg0, void *arg1, Main_0201c010 *arg2, int arg3, int arg4, int arg5, int arg6, int arg7, int arg8, int arg9, int arg10, int arg11);

int func_ov017_0226025c(Item *item) {
    Main_0201c010 pos;
    CellAnimation *sprite = data_ov017_022607f0[item->unk6];
    int frame = item->unk7;
    int pressed = 0;

    pos.x = item->unk0_7 << 12;
    pos.y = item->unk0_16 << 12;
    if (item->unk0_3 == 1) {
        pressed = 1;
    }
    if (item->unk7 != 0xff) {
        G2d_ApplyCellFrame(sprite, frame);
    } else if (pressed) {
        sprite->control.active = 1;
    } else {
        sprite->control.active = 0;
    }
    if (pressed) {
        pos.y += 0x1000;
        if (item->unk6 == 3 && frame == 0) {
            G2d_ApplyCellFrame(sprite, 1);
        }
    }
    func_0201c010((void *)1, sprite->cell, &pos, 0, 0, 0, 0, 0, 0x80, 0, 0, 0);
    return 0;
}
