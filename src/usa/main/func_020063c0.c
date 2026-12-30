#include "../game/touch.h"

extern unsigned int func_02006410(u32 bits);

int func_020063c0(void) {
    if (gTouchState.pressed) {
        if ((int)func_02006410(gTouchState.history & 0x3fffffff) >= 2) {
            return 1;
        }
    }
    return 0;
}
