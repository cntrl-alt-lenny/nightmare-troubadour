#include "../game/main_shared.h"
#include "../game/ov014_shared.h"
#include "../game/scene2d.h"
#include "../game/sprite_cell.h"

extern int func_ov014_0227405c(void);
extern Sprite *func_0201be20(int engine, const SpriteCell *cell, const int *position, unsigned short affine, int doubleSize, const SpriteMatrix *matrix, int order, int priority, int pictureOffset, int paletteOffset, int mode, int mosaic);

void func_ov014_02273e48(int arg0, int arg1, int arg2, int arg3)
{
    int i;
    CellAnimation *sprite;
    int hidden;
    int pos[2];
    int unk24;
    int unk28;
    int unk2c;

    for (i = 0; i < 4; i++) {
        unk24 = 0;
        unk28 = 0x11;
        hidden = 0;
        unk2c = 0;
        sprite = data_ov014_02274ec0.unk160[i];
        switch (i) {
        case 3:
            if (!func_ov014_0227405c()) {
                unk2c = 1;
                if (arg0 == 0) {
                    hidden = 1;
                }
                pos[0] = 0x80000;
                pos[1] = 0x60000;
                if (arg3 != 0) {
                    CellAnimation_SetFrame(sprite, 1);
                    CellAnimation_SetActive(sprite, 0);
                } else {
                    CellAnimation_SetFrame(sprite, 0);
                    CellAnimation_SetActive(sprite, 0);
                }
            } else {
                hidden = 1;
            }
            break;
        case 0:
            if (arg1 == 0) {
                hidden = 1;
            }
            pos[0] = arg2 << 12;
            pos[1] = 0x60000;
            unk24 = 2;
            break;
        case 1:
            if (arg0 == 0) {
                hidden = 1;
            }
            pos[0] = 0x80000;
            pos[1] = 0x60000;
            break;
        case 2:
            pos[0] = 0x80000;
            pos[1] = 0x60000;
            unk28 = 0x12;
            if (arg3 > 1) {
                CellAnimation_SetFrame(sprite, 1);
                CellAnimation_SetActive(sprite, 0);
            } else {
                CellAnimation_SetFrame(sprite, 0);
                CellAnimation_SetActive(sprite, 0);
            }
            break;
        }
        if (!hidden) {
            func_0201be20(2, sprite->currentCell, pos, i, 0, 0, unk28, unk24, data_ov014_02274aa4[i].x, data_ov014_02274aa4[i].y, unk2c, 0);
        }
    }
}
