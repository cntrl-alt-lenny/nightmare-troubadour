#include <nitro/mi.h>
#include "game/ov004_shared.h"

int func_ov004_021bd180(Ov004_021bb7d0 *self) {
    MI_CpuClear32(&data_ov004_021bed30, sizeof(*self));
    self->unk4 = 0;
    self->unk8 = 0;
    self->unk14 = 4;
    self->unk18 = 3;
    return 1;
}
