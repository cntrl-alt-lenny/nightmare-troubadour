#include "game/main_shared.h"
#include "game/ov014_shared.h"
#include "game/scene2d.h"

extern Ov014_022601e0 data_ov014_022601e0;
extern Main_0201c010 data_ov014_0225fca4[];

extern int func_ov014_0225f25c(void);
extern int func_0201c010(int arg0, void *arg1, Main_0201c010 *arg2, u16 arg3, int arg4, int arg5, int arg6, int arg7, int arg8, int arg9, int arg10, int arg11);

void func_ov014_0225f048(int arg0, int arg1, int arg2, int arg3)
{
    int i;
    CellAnimation *sprite;
    int hidden;
    Main_0201c010 pos;
    int unk24;
    int unk28;
    int unk2c;

    for (i = 0; i < 4; i++) {
        unk24 = 0;
        unk28 = 0x11;
        hidden = 0;
        unk2c = 0;
        sprite = data_ov014_022601e0.unk160[i];
        switch (i) {
        case 3:
            if (!func_ov014_0225f25c()) {
                unk2c = 1;
                if (arg0 == 0) {
                    hidden = 1;
                }
                pos.x = 0x80000;
                pos.y = 0x60000;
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
            pos.x = arg2 << 12;
            pos.y = 0x60000;
            unk24 = 2;
            break;
        case 1:
            if (arg0 == 0) {
                hidden = 1;
            }
            pos.x = 0x80000;
            pos.y = 0x60000;
            break;
        case 2:
            pos.x = 0x80000;
            pos.y = 0x60000;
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
            func_0201c010(2, sprite->cell, &pos, i, 0, 0, unk28, unk24, data_ov014_0225fca4[i].x, data_ov014_0225fca4[i].y, unk2c, 0);
        }
    }
}
