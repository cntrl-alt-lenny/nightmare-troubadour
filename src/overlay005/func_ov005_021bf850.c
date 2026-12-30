#include "game/memory_clear.h"
#include "game/ov005_shared.h"

int func_ov005_021bf850(Ov005_021bf1e8 *self) {
    MI_CpuClear32(&data_ov005_021c0b60, sizeof(data_ov005_021c0b60));
    self->unk4 = 0;
    self->unk8 = 0;
    self->unk36c = 0x14;
    self->unk370.value = 0;
    self->unk374.value = 0;
    return 1;
}
