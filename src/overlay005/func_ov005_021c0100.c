#include "game/memory_clear.h"

typedef struct Unk021c0ef4 {
    void *unk0;
    int unk4;
    int unk8;
    char padc[8];
    int unk14;
    char pad18[4];
    int unk1c;
    int unk20;
    char pad24[8];
    int unk2c;
    char pad30[0x3c];
    int unk6c;
    int unk70;
} Unk021b7a04;

extern Unk021b7a04 data_ov005_021c0ef4;

int func_ov005_021c0100(Unk021b7a04 *self) {
    MI_CpuClear32(&data_ov005_021c0ef4, 0x74);
    self->unk4 = 0;
    self->unk8 = 0;
    self->unk0 = 0;
    self->unk14 = 0;
    self->unk1c = 0;
    self->unk20 = 0;
    self->unk2c = 0x100;
    self->unk6c = 1;
    self->unk70 = 0;
    return 1;
}
