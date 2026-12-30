#include "game/memory_clear.h"

typedef struct {
    void *unk0;
    int unk4;
    int unk8;
} UnkStruct;

typedef struct {
    char pad0[0x58];
} UnkStruct2;

extern UnkStruct2 data_ov006_021c03f4;

int func_ov006_021bf034(UnkStruct *self) {
    MI_CpuClear32(&data_ov006_021c03f4, sizeof(data_ov006_021c03f4));
    self->unk4 = 0;
    self->unk8 = 0;
    return 1;
}
