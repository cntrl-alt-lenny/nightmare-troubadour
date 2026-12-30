#include "game/memory_clear.h"

typedef unsigned int u32;

typedef struct {
    char pad0[0x88];
} UnkStruct_02190a0c;

extern UnkStruct_02190a0c data_02190a0c;

int func_02021ae4(void) {
    MI_CpuClear32(&data_02190a0c, sizeof(data_02190a0c));
    return 1;
}
