#include "game/memory_clear.h"

typedef struct {
    int unk0;
    int unk4;
    int unk8;
} Ov000Vec;

void func_ov000_021b8dec(Ov000Vec *obj) {
    MI_CpuClear32(obj, sizeof(*obj));
    obj->unk8 = 0x1000;
}
