#include "../game/ov022_shared.h"

extern u32 func_020064b8(void);
extern int func_ov022_02279e74(void);
extern void func_ov022_02279df4(int choice);
extern void func_ov022_02279d88(void);
extern int func_ov022_02279bb0(void);
extern void func_ov022_02279d34(void);

void func_ov022_02279904(void) {
    Ov022_02267e44 *scene = &data_ov022_0227ed84;

    if (scene->unk4c != 0) {
        return;
    }
    if (scene->unk1f4 == 0) {
        if (Touch_IsHeld() || func_020064b8()) {
            int x, y;
            int row;

            Touch_GetPoint(&x, &y);
            if (y < 0x48) {
                return;
            }
            if (y >= 0xa8) {
                return;
            }
            if (x < 0x48) {
                return;
            }
            if (x >= 0xef) {
                return;
            }
            row = (y - 0x48) / 24;
            if (row == 3) {
                row += func_ov022_02279e74();
            }
            if (Touch_IsPressed()) {
                func_ov022_02279df4(row);
            }
            if (scene->unk1fc != row) {
                return;
            }
            if (func_020064b8()) {
                func_ov022_02279d88();
            }
        } else {
            if (data_020933a0.unk44 & 1) {
                func_ov022_02279d88();
            } else {
                u32 keys = data_020933a0.unk46;

                if (keys & 0xc0) {
                    if (keys & 0x40) {
                        int choice = scene->unk1fc;

                        func_ov022_02279df4(choice - 1 - (choice == 4));
                    } else if (keys & 0x80) {
                        func_ov022_02279df4(scene->unk1fc + 1);
                    }
                }
            }
        }
    } else {
        if (func_ov022_02279bb0()) {
            return;
        }
        if (Touch_IsHeld() || func_020064b8()) {
            int x, y;
            int row;

            Touch_GetPoint(&x, &y);
            if (y < 0x48) {
                return;
            }
            if (y >= 0xa8) {
                return;
            }
            if (x < 0x48) {
                return;
            }
            if (x >= 0xef) {
                return;
            }
            row = (y - 0x48) / 24;
            if (row == 3) {
                row += func_ov022_02279e74();
            }
            if (scene->unk1fc == row) {
                return;
            }
            if (func_020064b8()) {
                func_ov022_02279d34();
            }
        } else {
            if (data_020933a0.unk44 & 2) {
                func_ov022_02279d34();
            }
        }
    }
}
