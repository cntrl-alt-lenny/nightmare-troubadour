#include "game/memory_clear.h"
#include "game/ov009_shared.h"

typedef struct {
    void *unk0;
    int unk4;
    int unk8;
} Struct_021b6880;

int func_ov009_021b6880(Struct_021b6880 *arg0) {
    MI_CpuClear32(&data_ov009_021b6954, sizeof(data_ov009_021b6954));
    arg0->unk4 = 0;
    arg0->unk8 = 0;
    return 1;
}
