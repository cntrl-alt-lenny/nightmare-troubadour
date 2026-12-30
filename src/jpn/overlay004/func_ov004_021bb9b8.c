#include <nitro/mi.h>
#include "../game/ov004_shared.h"

int func_ov004_021bb9b8(Ov004_021bedd4 *self) {
    MI_CpuClear32(&data_ov004_021bca94, sizeof(data_ov004_021bca94));
    self->unk4 = 0;
    self->unkC = 0;
    return 1;
}
