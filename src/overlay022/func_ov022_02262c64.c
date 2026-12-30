#include "game/ov022_shared.h"

extern u32 func_02006590(void);
extern void func_02019c18(void);

int func_ov022_02262c64(void) {
    Ov022_02267e44 *scene = &data_ov022_02267e44;
    int isPressed = 0;
    int x, y;

    if (scene->unk4c != 0) {
        return isPressed;
    }
    if (scene->unk1f4 != 0) {
        return isPressed;
    }
    if (Touch_IsHeld() != 0 || func_02006590() != 0) {
        Touch_GetPoint(&x, &y);
        if (x >= 0xdc && x < 0xf4 && y >= 8 && y < 0x20) {
            isPressed = 1;
            if (func_02006590() != 0) {
                func_02019c18();
                scene->unk40 = 0;
                Sound_PlayEffect(0x42, -1, 0, isPressed);
            }
        }
    } else if (data_02094c60.unk44 & 0x400) {
        isPressed = 1;
        func_02019c18();
        scene->unk40 = 0;
        Sound_PlayEffect(0x42, -1, 0, isPressed);
    }
    return isPressed;
}
