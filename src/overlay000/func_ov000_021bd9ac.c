#include "game/memory_clear.h"

typedef struct {
    char pad0[0x26dc];
} Unk0225a858;

extern Unk0225a858 data_ov000_0225a858;

void func_ov000_021bd9ac(void) {
    MI_CpuClear32(&data_ov000_0225a858, sizeof(data_ov000_0225a858));
}
