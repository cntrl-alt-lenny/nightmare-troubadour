#include "game/memory_clear.h"

typedef struct {
    int unk0;
    int unk4;
    int unk8;
    int unkc;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
} Struct_ov004_021bdadc;

extern char data_ov004_021beda4[];

int func_ov004_021bdadc(Struct_ov004_021bdadc *self) {
    MI_CpuClear32(data_ov004_021beda4, 0x24);
    self->unk4 = 0;
    self->unk8 = 0;
    self->unk10 = 0;
    self->unk14 = 0;
    self->unk18 = 0;
    self->unk1c = 0;
    return 1;
}
