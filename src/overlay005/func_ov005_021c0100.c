#include "game/memory_clear.h"
#include "game/ov005_shared.h"

int func_ov005_021c0100(Ov005_021c0ef4 *self) {
    MI_CpuClear32(&data_ov005_021c0ef4, 0x74);
    self->unk4 = 0;
    self->unk8 = 0;
    self->script = 0;
    self->unk14 = 0;
    self->unk1c = 0;
    self->unk20 = 0;
    self->unk2c = 0x100;
    self->unk6c = 1;
    self->unk70 = 0;
    return 1;
}
