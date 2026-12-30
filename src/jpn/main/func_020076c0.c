#include "../game/save.h"

int func_020076c0(int bit, int set) {
    if (set) {
        gSave.unkc60 |= 1 << bit;
    } else {
        gSave.unkc60 &= ~(1 << bit);
    }
    return 1;
}
