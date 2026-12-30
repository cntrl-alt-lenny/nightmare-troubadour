#include "game/memory_clear.h"

typedef struct {
    int unk0;
    int unk4;
    int unk8;
    int unkc;
    int unk10;
} Struct_ov010_021bec10;

extern char data_ov010_021c0844[];

int func_ov010_021bec10(Struct_ov010_021bec10 *self) {
    MI_CpuClear32(data_ov010_021c0844, 0x20);
    self->unk4 = 0;
    self->unk8 = 0;
    self->unkc = 0;
    self->unk10 = -1;
    return 1;
}
