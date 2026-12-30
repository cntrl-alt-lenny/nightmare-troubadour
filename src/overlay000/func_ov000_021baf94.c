#include "game/memory_clear.h"
#include "game/ov000_shared.h"

void func_ov000_021baf94(Ov000_021bafcc *arg0)
{
    MI_CpuClear32(arg0, sizeof(Ov000_021bafcc));
    arg0->unk14 = 0x1000;
}
