#include "game/memory_clear.h"

typedef struct {
    int unk0;
    int unk4;
    int unk8;
    int unkC;
} Unk021bdcc8;

extern char data_ov004_021bedd4[];

int func_ov004_021bdcc8(Unk021bdcc8 *self) {
    MI_CpuClear32(data_ov004_021bedd4, 0x10);
    self->unk4 = 0;
    self->unkC = 0;
    return 1;
}
