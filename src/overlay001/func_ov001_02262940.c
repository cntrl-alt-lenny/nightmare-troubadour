#include "game/main_shared.h"
#include "game/ov001_shared.h"

typedef struct {
    char pad0[8];
    int unk8;
    char padc[0x20];
    void *unk2c;
} CellAnimationView;

typedef struct {
    u32 unk0_0 : 3;
    u32 unk0_3 : 4;
    u32 unk0_7 : 9;
    u32 unk0_16 : 9;
    u32 unk0_25 : 7;
    char pad4[2];
    u8 unk6;
    u8 unk7;
    u8 unk8;
} UnkSprite;

extern CellAnimationView *data_ov001_02263220[];
extern Ov001_022631e8 data_ov001_022631e8;
extern void G2d_ApplyCellFrame(CellAnimation *sprite, int frame);
extern int func_0201c010(int arg0, void *arg1, Main_0201c010 *arg2, int arg3, int arg4, int arg5, int arg6, int arg7, int arg8, int arg9, int arg10, int arg11);

int func_ov001_02262940(UnkSprite *sprite) {
    Ov001_022631e8 *work = &data_ov001_022631e8;
    CellAnimationView *cell = data_ov001_02263220[sprite->unk6];
    int selected = 0;
    int unk8 = 0;
    int unk9 = 0;
    u16 frame = sprite->unk7;
    Main_0201c010 pos;

    pos.x = sprite->unk0_7 << 12;
    pos.y = sprite->unk0_16 << 12;
    if (sprite->unk0_3 == 1 || (work->unka378 != -1 && sprite->unk8 == work->unk4[work->unka378])) {
        selected = 1;
    }
    if (sprite->unk7 != 0xff) {
        if (selected && (frame == 0xc || frame == 0x26)) {
            frame++;
        }
        G2d_ApplyCellFrame((CellAnimation *)cell, frame);
    } else {
        if (selected) {
            cell->unk8 = 1;
        } else {
            cell->unk8 = 0;
            G2d_ApplyCellFrame((CellAnimation *)cell, 0);
        }
        switch (sprite->unk6) {
        case 8:
            unk8 = 0xc000;
            unk9 = 0x400;
            break;
        default:
            unk8 = 0x4000;
            unk9 = 0x200;
            break;
        }
    }
    if (selected) {
        pos.y += 0x1000;
    }
    func_0201c010((int)2, cell->unk2c, &pos, 0, 0, 0, 0, 1, unk8, unk9, 0, 0);
    return 0;
}
