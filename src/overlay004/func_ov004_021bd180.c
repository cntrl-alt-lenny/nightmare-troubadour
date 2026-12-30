#include "game/memory_clear.h"

typedef struct {
    char pad0[4];
    int unk4;
    int unk8;
    char padC[8];
    int unk14;
    int unk18;
} Unk021bd180;

extern char data_ov004_021bed30[];

int func_ov004_021bd180(Unk021bd180 *self) {
    MI_CpuClear32(data_ov004_021bed30, 0x68);
    self->unk4 = 0;
    self->unk8 = 0;
    self->unk14 = 4;
    self->unk18 = 3;
    return 1;
}
