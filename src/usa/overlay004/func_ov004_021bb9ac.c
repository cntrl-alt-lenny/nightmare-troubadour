#include <nitro/mi.h>
#include "../game/ov004_shared.h"

int func_ov004_021bb9ac(Ov004_021bd310 *self) {
    MI_CpuClear32(&data_ov004_021bcc44, sizeof(data_ov004_021bcc44));
    self->state = 0;
    self->timer = 0;
    self->unk10 = 0;
    self->unk14 = 0;
    self->unk18 = 0;
    self->unk1C = 0;
    return 1;
}
