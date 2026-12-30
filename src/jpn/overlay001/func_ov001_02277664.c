#include "../game/main_shared.h"
#include "../game/ov001_shared.h"
#include "../game/sprite_cell.h"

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

extern void G2d_ApplyCellFrame(CellAnimation *sprite, int frame);
extern Sprite *func_0201be20(int engine, const SpriteCell *cell, const int *position, unsigned short affine, int doubleSize, const SpriteMatrix *matrix, int order, int priority, int pictureOffset, int paletteOffset, int mode, int mosaic);

int func_ov001_02277664(UnkSprite *sprite) {
    Ov001_022631e8 *work = &data_ov001_02277e48;
    CellAnimation *cell = data_ov001_02277e78[sprite->unk6];
    int selected = 0;
    int unk8 = 0;
    int unk9 = 0;
    u16 frame = sprite->unk7;
    int pos[2];

    pos[0] = sprite->unk0_7 << 12;
    pos[1] = sprite->unk0_16 << 12;
    if (sprite->unk0_3 == 1 || (work->unka378 != -1 && sprite->unk8 == work->unk4[work->unka378])) {
        selected = 1;
    }
    if (sprite->unk7 != 0xff) {
        if (selected && (frame == 0xc || frame == 0x26)) {
            frame++;
        }
        G2d_ApplyCellFrame(cell, frame);
    } else {
        if (selected) {
            cell->control.active = 1;
        } else {
            cell->control.active = 0;
            G2d_ApplyCellFrame(cell, 0);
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
        pos[1] += 0x1000;
    }
    func_0201be20(2, cell->currentCell, pos, 0, 0, 0, 0, 1, unk8, unk9, 0, 0);
    return 0;
}
