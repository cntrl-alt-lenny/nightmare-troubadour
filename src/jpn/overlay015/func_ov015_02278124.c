#include "../game/main_shared.h"
#include "../game/scene2d.h"
#include "../game/ov000_core.h"
#include "../game/sprite_cell.h"

extern CellAnimation *data_ov015_0227f138[];
extern void G2d_ApplyCellFrame(CellAnimation *sprite, int frame);
extern Sprite *func_0201be20(int engine, const SpriteCell *cell, const int *position, unsigned short affine, int doubleSize, const SpriteMatrix *matrix, int order, int priority, int pictureOffset, int paletteOffset, int mode, int mosaic);

int func_ov015_02278124(Ov000Button *button) {
    CellAnimation *sprite = data_ov015_0227f138[button->animation];
    int frame = button->frame;
    int selected = 0;
    u8 *offset;
    int pos[2];

    pos[0] = button->x << 12;
    pos[1] = button->y << 12;
    if (button->state == 1) {
        selected = 1;
    }
    if (button->frame != 0xff) {
        G2d_ApplyCellFrame(sprite, frame);
    }
    offset = &button->unk9;
    if (selected) {
        if (*offset < 0x80) {
            *offset += 0x20;
        }
    } else {
        if (*offset != 0) {
            *offset -= 0x20;
        }
    }
    pos[1] -= (*offset * 10 / 128) << 12;
    func_0201be20(1, sprite->currentCell, pos, 0, 0, 0, 0x10, 0, 0x80, 0, 0, 0);
    if (selected) {
        G2d_ApplyCellFrame(sprite, 8);
        func_0201be20(1, sprite->currentCell, pos, 0, 0, 0, 0x10, 0, 0x80, 0, 0, 0);
    }
    return 0;
}
