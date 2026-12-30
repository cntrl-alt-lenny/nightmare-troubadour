#include "../game/ov018_shared.h"

typedef unsigned short u16;
typedef unsigned int u32;

extern void func_ov018_02276ee8(u32 id);

void func_ov018_02276ea4(u32 id)
{
    data_ov018_022772a0.unk2c8_9 = id;
    func_ov018_02276ee8(id);
}
