#include "game/memory_clear.h"
#include "game/ov006_shared.h"

typedef struct {
    void *unk0;
    int unk4;
    int unk8;
} UnkStruct;

int func_ov006_021bf034(UnkStruct *self) {
    MI_CpuClear32(&data_ov006_021c03f4, sizeof(data_ov006_021c03f4));
    self->unk4 = 0;
    self->unk8 = 0;
    return 1;
}
