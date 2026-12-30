#include "../game/main_shared.h"
#include "../game/scene2d.h"
#include "../game/sprite_cell.h"

typedef struct {
    u32 unk0_0 : 3;
    u32 unk0_3 : 4;
    u32 x : 9;
    u32 y : 9;
    u32 unk0_25 : 7;
    char pad4[2];
    u8 unk6;
    u8 unk7;
} Button;

extern CellAnimation *data_ov015_022809ec[];
extern void G2d_ApplyCellFrame(CellAnimation *sprite, int frame);
extern Sprite *func_0201be20(int engine, const SpriteCell *cell, const int *position, unsigned short affine, int doubleSize, const SpriteMatrix *matrix, int order, int priority, int pictureOffset, int paletteOffset, int mode, int mosaic);

int func_ov015_0227e2d0(Button *button) {
    int position[2];
    CellAnimation *sprite = data_ov015_022809ec[button->unk6];
    u16 frame = button->unk7;
    int pressed = 0;

    position[0] = button->x << 12;
    position[1] = button->y << 12;
    if (button->unk0_3 == 1) {
        pressed = 1;
        if (frame == 5) {
            frame++;
        }
    }
    if (button->unk7 != 0xff) {
        G2d_ApplyCellFrame(sprite, frame);
    } else if (pressed) {
        sprite->control.active = 1;
    } else {
        sprite->control.active = 0;
    }
    if (pressed) {
        position[1] += 0x1000;
    }
    func_0201be20(1, sprite->currentCell, position, 0, 0, 0, 0, 0, 0x80, 0, 0, 0);
    return 0;
}
