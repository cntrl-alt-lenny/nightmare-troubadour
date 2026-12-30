#include "../game/ov000_curve.h"
#include "../game/scene2d.h"
#include "../game/ov022_shared.h"

extern struct SoundEntry *func_0202d568(int sound, int slot, int value, int flags);

typedef unsigned short u16;

struct SoundEntry;

extern unsigned int Touch_IsHeld(void);
extern u32 func_020064b8(void);
extern void Touch_GetStartPoint(int *x, int *y);
extern void Touch_GetPoint(int *x, int *y);
extern void func_ov022_0227b20c(void);
extern int func_ov022_0227bbd4(void);

void func_ov022_0227ae34(void) {
    Ov022_02267e44 *scene = &data_ov022_0227ed84;
    int x;
    int y;
    int startX;
    int startY;
    int row;

    data_ov022_0227fd84.unk190 = 0;
    if (scene->unk4c != 0) {
        return;
    }
    func_ov000_021b467c(&scene->unk11b0);
    scene->unk1184 = func_ov000_021b4b28(&scene->unk11b0);

    if (Touch_IsHeld() || func_020064b8()) {
        Touch_GetStartPoint(&startX, &startY);
        Touch_GetPoint(&x, &y);
        if (startX >= 0xe8) {
            return;
        }
        if (startY >= 0xa0) {
            if (x < 0x40) {
                return;
            }
            if (x >= 0xc0) {
                return;
            }
            if (y < 0xa7) {
                return;
            }
            if (y >= 0xbf) {
                return;
            }
            scene->unk1190 = 1;
            if (func_020064b8()) {
                func_ov022_0227b20c();
            }
            return;
        }
        if (startX < 0x10) {
            return;
        }
        if (startY < 0x18) {
            return;
        }
        if (startY >= 0xa0) {
            return;
        }
        row = (y - 0x22) / 20;
        if (y >= 0x22 && (y - 0x22) % 20 < 2) {
            scene->unk50 = 1;
            return;
        }
        if (y < 0x22) {
            row = 0;
            scene->unk1194++;
            if (scene->unk1194 % 8 == 0) {
                row = -1;
            }
        } else if (row >= 6) {
            row = 5;
            scene->unk1194++;
            if (scene->unk1194 % 8 == 0) {
                row = 6;
            }
        } else {
            scene->unk1194 = 0;
        }
        row += scene->unk1188;
        if (row < 0) {
            return;
        }
        if (row >= func_ov022_0227bbd4()) {
            return;
        }
        if (scene->unk118c != row) {
            scene->unk118c = row;
            func_0202d568(0x38, -1, 0, 1);
        }
        if (scene->unk118c < scene->unk1184) {
            scene->unk1184 = scene->unk118c;
        } else if (scene->unk118c > scene->unk1184 + 5) {
            scene->unk1184 = scene->unk118c - 5;
        }
        return;
    }

    if (data_020933a0.unk44 & 1) {
        scene->unk1190 = 1;
        func_ov022_0227b20c();
        if (scene->unk118c < scene->unk1184) {
            scene->unk1184 = scene->unk118c;
        } else if (scene->unk118c > scene->unk1184 + 5) {
            scene->unk1184 = scene->unk118c - 5;
        }
        return;
    }
    if (!(data_020933a0.unk46 & 0xc0)) {
        return;
    }
    if ((data_020933a0.unk46 & 0x40) && scene->unk118c > 0) {
        scene->unk118c--;
        func_0202d568(0x38, -1, 0, 1);
    }
    if ((data_020933a0.unk46 & 0x80) && scene->unk118c < func_ov022_0227bbd4() - 1) {
        scene->unk118c++;
        func_0202d568(0x38, -1, 0, 1);
    }
    if (scene->unk118c < scene->unk1184) {
        scene->unk1184 = scene->unk118c;
    } else if (scene->unk118c > scene->unk1184 + 5) {
        scene->unk1184 = scene->unk118c - 5;
    }
}
