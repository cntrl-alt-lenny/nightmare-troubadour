#include "../game/ov000_curve.h"
#include "../game/scene2d.h"
#include "../game/ov022_shared.h"

extern struct SoundEntry *func_0202d568(int sound, int slot, int value, int flags);

typedef unsigned short u16;
typedef unsigned int u32;

struct SoundEntry;

extern unsigned int Touch_IsHeld(void);
extern u32 func_020064b8(void);
extern void Touch_GetStartPoint(int *x, int *y);
extern void Touch_GetPoint(int *x, int *y);
extern void func_ov022_02277ee0(int index);
extern int func_ov022_02278428(void);
extern int func_ov022_02278344(void);
extern void func_ov022_022786d8(int arg0, int arg1);

void func_ov022_02277994(void) {
    Ov022_02267e44 *scene = &data_ov022_0227ed84;
    int button = 2;
    int isReturn = 0;
    int i;
    int x;
    int y;
    int startX;
    int startY;

    scene->unk8c = -1;
    if (scene->unk70 >= 0x100) {
        return;
    }
    scene->unk78 = 0;
    scene->unk88 = scene->unk88 < 0 ? 0 : scene->unk88;
    for (i = scene->unk7c; i < 32; i++) {
        if (func_ov022_02278010(i, 0)) {
            scene->unk7c = scene->unk7c > i + 1 ? scene->unk7c : i + 1;
            scene->unk1dc.total = scene->unk7c * 8;
        }
    }
    if (scene->unk7c >= 3) {
        scene->unk98 = 8;
    }
    for (i = 0; i < 4; i++) {
        int index = i + scene->unk88 / 64;

        func_ov022_02278010(index, &scene->unk9c[index % 4]);
    }
    if (scene->unk70 == 0) {
        func_ov000_021b467c(&scene->unk1dc);
        scene->unk88 = func_ov000_021b4b28(&scene->unk1dc) * 8;
        if (Touch_IsHeld() || func_020064b8()) {
            Touch_GetStartPoint(&startX, &startY);
            Touch_GetPoint(&x, &y);
            if (startX >= 0 && startX < 0xec && y < 0xa0 && startY < 0xa0) {
                int listY = scene->unk88 + y;
                int row = listY / 64;
                int rowY = listY % 64;
                int slot;

                if (rowY < 4 || rowY >= 60) {
                    scene->unk50 = 1;
                }
                scene->unk74 = row;
                slot = row % 4;
                if (scene->unk13c[slot].unk0 == 1 || scene->unk13c[slot].unk0 >= 0xfa0) {
                    scene->unk8c = slot;
                    if (func_020064b8()) {
                        func_ov022_02277ee0(row);
                    }
                }
            }
        } else if (data_020933a0.unk44 & 1) {
            if (scene->unk74 * 64 >= scene->unk88 &&
                scene->unk74 * 64 + 64 <= scene->unk88 + 0xa0 &&
                func_ov022_02278010(scene->unk74, 0)) {
                scene->unk8c = scene->unk74 % 4;
                if (scene->unk13c[scene->unk74 % 4].unk0 == 1 ||
                    scene->unk13c[scene->unk74 % 4].unk0 >= 0xfa0) {
                    func_ov022_02277ee0(scene->unk74);
                }
            }
        } else {
            int count = 0;
            int last = 0;

            for (i = 0; i < scene->unk7c; i++) {
                if (func_ov022_02278010(i, 0)) {
                    last = i;
                    count++;
                }
            }
            if (count == 0) {
                scene->unk50 = 1;
            }
            if (count == 1) {
                scene->unk74 = last;
            } else if (data_020933a0.unk46 & 0x40) {
                int index;

                for (index = scene->unk74 - 1; index >= 0; index--) {
                    if (func_ov022_02278010(index, 0)) {
                        scene->unk74 = index;
                        if (scene->unk74 * 64 < scene->unk88) {
                            scene->unk88 = scene->unk74 * 64;
                        } else if (scene->unk74 * 64 + 64 > scene->unk88 + 0xa0) {
                            scene->unk88 = scene->unk74 * 64 - 0x60;
                        }
                        func_ov000_021b4b20(&scene->unk1dc, scene->unk88 / 8);
                        func_0202d568(0x38, -1, 0, 1);
                        break;
                    }
                }
            } else if (data_020933a0.unk46 & 0x80) {
                int index;

                for (index = scene->unk74 + 1; index < scene->unk7c; index++) {
                    if (func_ov022_02278010(index, 0)) {
                        scene->unk74 = index;
                        if (scene->unk74 * 64 < scene->unk88) {
                            scene->unk88 = scene->unk74 * 64;
                        } else if (scene->unk74 * 64 + 64 > scene->unk88 + 0xa0) {
                            scene->unk88 = scene->unk74 * 64 - 0x60;
                        }
                        func_ov000_021b4b20(&scene->unk1dc, scene->unk88 / 8);
                        func_0202d568(0x38, -1, 0, 1);
                        break;
                    }
                }
            }
        }
        button = func_ov022_02278428();
        isReturn = func_ov022_02278344();
    }
    func_ov022_022786d8(button + 3, isReturn);
}
