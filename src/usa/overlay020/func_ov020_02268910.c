#include "../game/save.h"

int func_ov020_02268910(void *unused, int x) {
    if (gSave.unk4_3) {
        return x >= 208;
    }
    return x < 48;
}
