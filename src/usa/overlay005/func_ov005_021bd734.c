#include <nitro/mi.h>
#include "../game/ov005_shared.h"

int func_ov005_021bd734(Ov005_021bf1e8 *self) {
    MI_CpuClear32(&data_ov005_021be9c0, sizeof(data_ov005_021be9c0));
    self->unk4 = 0;
    self->unk8 = 0;
    self->unk36c = 0x14;
    self->unk370.value = 0;
    self->unk374.value = 0;
    return 1;
}
