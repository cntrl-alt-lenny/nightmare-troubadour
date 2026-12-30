#include "../game/ov022_shared.h"

extern u32 func_02006488(void);
extern int func_ov022_02277c70(void);
extern void func_ov022_02277bf0(int choice);
extern void func_ov022_02277b84(void);
extern int func_ov022_022779ac(void);
extern void func_ov022_02277b30(void);

void func_ov022_02277700(void) {
    Ov022_02267e44 *scene = &data_ov022_0227cb84;

    if (scene->unk4c != 0) {
        return;
    }
    if (scene->unk1f4 == 0) {
        if (Touch_IsHeld() || func_02006488()) {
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
                row += func_ov022_02277c70();
            }
            if (Touch_IsPressed()) {
                func_ov022_02277bf0(row);
            }
            if (scene->unk1fc != row) {
                return;
            }
            if (func_02006488()) {
                func_ov022_02277b84();
            }
        } else {
            if (data_02093340.unk44 & 1) {
                func_ov022_02277b84();
            } else {
                u32 keys = data_02093340.unk46;

                if (keys & 0xc0) {
                    if (keys & 0x40) {
                        int choice = scene->unk1fc;

                        func_ov022_02277bf0(choice - 1 - (choice == 4));
                    } else if (keys & 0x80) {
                        func_ov022_02277bf0(scene->unk1fc + 1);
                    }
                }
            }
        }
    } else {
        if (func_ov022_022779ac()) {
            return;
        }
        if (Touch_IsHeld() || func_02006488()) {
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
                row += func_ov022_02277c70();
            }
            if (scene->unk1fc == row) {
                return;
            }
            if (func_02006488()) {
                func_ov022_02277b30();
            }
        } else {
            if (data_02093340.unk44 & 2) {
                func_ov022_02277b30();
            }
        }
    }
}
