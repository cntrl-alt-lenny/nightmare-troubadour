#include "../game/main_shared.h"
#include "../game/ov022_shared.h"

extern u32 func_02006488(void);
extern void Touch_GetStartPoint(int *x, int *y);
extern void func_ov022_0227633c(void);
extern void func_ov022_022762d0(void);

void func_ov022_02275fd8(void) {
    Ov022_02267e44 *scene = &data_ov022_0227cb84;
    int x, y, startY;

    scene->unk94 = 0;
    if (Touch_IsHeld() != 0 || func_02006488() != 0) {
        Touch_GetStartPoint(&x, &startY);
        Touch_GetPoint(&x, &y);
        if (startY >= 160) {
            return;
        }
        y -= 5 - scene->unk88;
        x -= 13;
        if (y < 107 || y >= 133) {
            return;
        }
        if (x >= 23 && x < 105) {
            scene->unk94 = 1;
            if (func_02006488() != 0) {
                func_ov022_0227633c();
            }
        }
        if (x >= 127 && x < 209) {
            scene->unk94 = 2;
            if (func_02006488() != 0) {
                func_ov022_022762d0();
            }
        }
    } else {
        if (data_02093340.unk44 & 1) {
            scene->unk94 = 1;
            func_ov022_0227633c();
        } else if (data_02093340.unk44 & 2) {
            scene->unk94 = 2;
            func_ov022_022762d0();
        }
    }
}
