#include "game/memory_clear.h"

typedef struct {
    void *unk0;
    int unk4;
    int unk8;
    char padc[0xa0];
    int unkac;
    char padb0[0x10];
} UnkStruct;

extern UnkStruct data_ov005_021c0a94;

int func_ov005_021bf198(UnkStruct *self) {
    MI_CpuClear32(&data_ov005_021c0a94, sizeof(data_ov005_021c0a94));
    self->unk4 = 0;
    self->unk8 = 0;
    self->unkac = 0;
    return 1;
}
