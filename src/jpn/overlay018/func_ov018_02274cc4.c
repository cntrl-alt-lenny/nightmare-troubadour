#include "../game/ov018_shared.h"

typedef unsigned short u16;
typedef unsigned int u32;

extern void func_ov018_02274d08(u32 id);

void func_ov018_02274cc4(u32 id)
{
    data_ov018_022750c0.unk2c8_9 = id;
    func_ov018_02274d08(id);
}
