#include "../game/main_shared.h"

extern u32 Touch_IsHeld(void);
extern u32 func_02006488(void);
extern void Touch_GetStartPoint(int *x, int *y);
extern void Touch_GetPoint(int *x, int *y);
extern void func_ov022_022763f8(void);

int func_ov022_02276224(void) {
    int isPressed = 0;
    int x, y, startY;

    if (Touch_IsHeld() != 0 || func_02006488() != 0) {
        Touch_GetStartPoint(&x, &startY);
        Touch_GetPoint(&x, &y);
        if (startY >= 0xa0 && y >= 0xa0 && x >= 0x58 && x < 0xd8) {
            isPressed = 1;
            if (func_02006488() != 0) {
                func_ov022_022763f8();
            }
        }
    } else if (data_02093340.unk44 & 0x800) {
        isPressed = 1;
        func_ov022_022763f8();
    }
    return isPressed;
}
