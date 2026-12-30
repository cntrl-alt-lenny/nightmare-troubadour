#include "game/memory_clear.h"

typedef struct {
    unsigned char unk0[0x680];
} Struct_0219beb4;

extern Struct_0219beb4 data_0219beb4;

int func_02024c38(void) {
    MI_CpuClear32(&data_0219beb4, sizeof(data_0219beb4));
    return 1;
}
