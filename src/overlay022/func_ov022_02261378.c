#include "game/ov022_shared.h"

extern u32 func_02006590(void);
extern void Touch_GetStartPoint(int *x, int *y);

int func_ov022_02261378(void) {
    Ov022_02267e44 *scene = &data_ov022_02267e44;
    int isPressed = 0;
    int x, y, startY;

    if (Touch_IsHeld() != 0 || func_02006590() != 0) {
        Touch_GetStartPoint(&x, &startY);
        Touch_GetPoint(&x, &y);
        if (startY >= 0xa0 && y >= 0xa2 && x >= 0xe4 && x < 0xfc) {
            isPressed = 1;
            if (func_02006590() != 0) {
                scene->unk40 = 9;
                Sound_PlayEffect(0x42, -1, 0, isPressed);
            }
        }
    } else if (data_02094c60.unk44 & 2) {
        isPressed = 1;
        scene->unk40 = 9;
        Sound_PlayEffect(0x42, -1, 0, isPressed);
    }
    return isPressed;
}
