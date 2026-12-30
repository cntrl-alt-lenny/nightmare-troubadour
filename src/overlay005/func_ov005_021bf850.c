#include "game/memory_clear.h"

typedef struct {
    void *unk0;
    int unk4;
    int unk8;
    char padc[0x360];
    int unk36c;
    int unk370;
    int unk374;
} Unk021bf850;

extern char data_ov005_021c0b60[];

int func_ov005_021bf850(Unk021bf850 *self) {
    MI_CpuClear32(data_ov005_021c0b60, 0x388);
    self->unk4 = 0;
    self->unk8 = 0;
    self->unk36c = 0x14;
    self->unk370 = 0;
    self->unk374 = 0;
    return 1;
}
