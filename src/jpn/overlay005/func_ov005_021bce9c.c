#include <nitro/mi.h>
#include "../game/ov005_shared.h"

int func_ov005_021bce9c(Ov005_021c0a94 *self) {
    MI_CpuClear32(&data_ov005_021be714, sizeof(data_ov005_021be714));
    self->unk4 = 0;
    self->unk8 = 0;
    self->unkac = 0;
    return 1;
}
