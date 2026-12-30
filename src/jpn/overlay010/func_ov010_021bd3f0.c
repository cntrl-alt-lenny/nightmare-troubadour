#include <nitro/mi.h>
#include "../game/ov010_shared.h"

void func_ov010_021bd3f0(Ov010_021bf204 *self) {
    MI_CpuClear32(&data_ov010_021be430, sizeof(data_ov010_021be430));
    self->unk4 = 0;
    self->unk8 = 0;
    self->script = 0;
    self->unk10 = 0;
    self->unk18 = 0;
    self->unk1c = 0;
    self->unk30 = 0x100;
    self->unk74 = 1;
    self->unk78 = 0;
}
