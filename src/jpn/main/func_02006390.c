#include "../game/touch.h"

extern unsigned int func_020063e0(u32 bits);

int func_02006390(void) {
    if (gTouchState.pressed) {
        if ((int)func_020063e0(gTouchState.history & 0x3fffffff) >= 2) {
            return 1;
        }
    }
    return 0;
}
