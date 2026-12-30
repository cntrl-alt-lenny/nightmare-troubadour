#include "game/memory_clear.h"

typedef unsigned int u32;

extern u32 data_ov015_0226ba38[3];

void func_ov015_022663f0(void) {
    MI_CpuClear32(data_ov015_0226ba38, sizeof(data_ov015_0226ba38));
}
