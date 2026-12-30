#include "game/memory_clear.h"

typedef struct {
    int unk0;
    int unk4;
    int unk8;
    char padc[0x24];
} Struct_ov007_021b8e90;

extern Struct_ov007_021b8e90 data_ov007_021b8e90;
extern void *func_0202d7fc(int a, int b, int c, int d);

int func_ov007_021b6d3c(Struct_ov007_021b8e90 *self) {
    MI_CpuClear32(&data_ov007_021b8e90, sizeof(data_ov007_021b8e90));
    self->unk4 = 0;
    self->unk8 = 0;
    func_0202d7fc(4, 1, 0, -1);
    return 1;
}
