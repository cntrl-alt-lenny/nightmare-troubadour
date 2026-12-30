#include <nitro/mi.h>
#include "../game/ov010_shared.h"

int func_ov010_021bc814(Ov010_021bea8c *self) {
    MI_CpuClear32(&data_ov010_021be404, 0x20);
    self->state = 0;
    self->unk8 = 0;
    self->card = 0;
    self->shownModel = -1;
    return 1;
}
