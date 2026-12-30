#include "game/memory_clear.h"

typedef struct {
    void *unk0;
    char pad4[0xc];
    int unk10;
} Struct_021b6954;

typedef struct {
    void *unk0;
    int unk4;
    int unk8;
} Struct_021b6880;

extern Struct_021b6954 data_ov009_021b6954;

int func_ov009_021b6880(Struct_021b6880 *arg0) {
    MI_CpuClear32(&data_ov009_021b6954, sizeof(data_ov009_021b6954));
    arg0->unk4 = 0;
    arg0->unk8 = 0;
    return 1;
}
