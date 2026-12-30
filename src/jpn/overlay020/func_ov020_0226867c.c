#include "../game/save.h"

int func_ov020_0226867c(void *unused, int x) {
    if (gSave.unk4_3) {
        return x >= 208;
    }
    return x < 48;
}
