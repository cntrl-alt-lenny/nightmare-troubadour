#include "game/memory_clear.h"

typedef unsigned int u32;

typedef struct {
    u32 unk0;
    u32 unk4;
    u32 unk8;
    u32 unkc;
} Struct_02117c7c;

extern Struct_02117c7c data_02117c7c;

void func_0200a278(void) {
    MI_CpuClear32(&data_02117c7c, sizeof(data_02117c7c));
}
