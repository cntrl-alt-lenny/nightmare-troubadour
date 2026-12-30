#include "game/memory_clear.h"

typedef struct {
    void *unk0;
    int unk4;
    int unk8;
    char padc[4];
    int unk10;
    char pad14[4];
    int unk18;
    int unk1c;
    char pad20[0x10];
    int unk30;
    char pad34[0x40];
    int unk74;
    int unk78;
} Unk021bf7c0;

extern char data_ov010_021c0870[];

void func_ov010_021bf81c(Unk021bf7c0 *self) {
    MI_CpuClear32(data_ov010_021c0870, 0x84);
    self->unk4 = 0;
    self->unk8 = 0;
    self->unk0 = 0;
    self->unk10 = 0;
    self->unk18 = 0;
    self->unk1c = 0;
    self->unk30 = 0x100;
    self->unk74 = 1;
    self->unk78 = 0;
}
