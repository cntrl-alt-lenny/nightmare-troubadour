#include "game/main_shared.h"

typedef unsigned int u32;

extern Main_02096fa8 data_02096fa8;

int func_ov020_0226ac7c(void *unused, int x) {
    if (data_02096fa8.unk4_3) {
        return x >= 208;
    }
    return x < 48;
}
