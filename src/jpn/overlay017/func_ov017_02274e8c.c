#include "../game/main_shared.h"
#include "../game/scene2d.h"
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
} Item;

extern CellAnimation *data_ov017_02275350[];

extern void G2d_ApplyCellFrame(CellAnimation *sprite, int frame);
extern Sprite *func_0201be20(int engine, const SpriteCell *cell, const int *position, unsigned short affine, int doubleSize, const SpriteMatrix *matrix, int order, int priority, int pictureOffset, int paletteOffset, int mode, int mosaic);

int func_ov017_02274e8c(Item *item) {
    int pos[2];
    CellAnimation *sprite = data_ov017_02275350[item->unk6];
    int frame = item->unk7;
    int pressed = 0;

    pos[0] = item->unk0_7 << 12;
    pos[1] = item->unk0_16 << 12;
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
        pos[1] += 0x1000;
        if (item->unk6 == 3 && frame == 0) {
            G2d_ApplyCellFrame(sprite, 1);
        }
    }
    func_0201be20(1, sprite->currentCell, pos, 0, 0, 0, 0, 0, 0x80, 0, 0, 0);
    return 0;
}
