#include <nitro/mi.h>

typedef struct {
    int unk0;
    int unk4;
    int unk8;
    char padC[0xaf0];
    int unkAFC;
    int unkB00;
    int unkB04;
} UnkStruct;

extern char data_ov003_021b8670[];

int func_ov003_021b4ebc(UnkStruct *self) {
    MI_CpuClear32(data_ov003_021b8670, sizeof(UnkStruct));
    self->unk4 = 0;
    self->unk8 = 0;
    self->unkAFC = 0;
    self->unkB00 = 0;
    self->unkB04 = 0;
    return 1;
}
