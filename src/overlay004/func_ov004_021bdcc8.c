#include "game/memory_clear.h"
#include "game/ov004_shared.h"

int func_ov004_021bdcc8(Ov004_021bedd4 *self) {
    MI_CpuClear32(&data_ov004_021bedd4, sizeof(data_ov004_021bedd4));
    self->unk4 = 0;
    self->unkC = 0;
    return 1;
}
