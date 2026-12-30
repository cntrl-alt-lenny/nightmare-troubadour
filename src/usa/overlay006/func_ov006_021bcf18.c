#include <nitro/mi.h>
#include "../game/ov006_shared.h"

int func_ov006_021bcf18(Ov006_021c03f4 *self) {
    MI_CpuClear32(&data_ov006_021be474, sizeof(data_ov006_021be474));
    self->unk4 = 0;
    self->unk8 = 0;
    return 1;
}
