#include "game/memory_clear.h"

typedef struct {
    char pad0[0x14];
    int unk14;
} Unk;

void func_ov000_021baf94(Unk *arg0)
{

    MI_CpuClear32(arg0, sizeof(Unk));
    arg0->unk14 = 0x1000;
}
