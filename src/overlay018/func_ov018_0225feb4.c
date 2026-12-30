#include "game/ov018_shared.h"

typedef unsigned short u16;
typedef unsigned int u32;

extern Ov018_022602c0 data_ov018_022602c0;
extern void func_ov018_0225fef8(u32 id);

void func_ov018_0225feb4(u32 id)
{
    data_ov018_022602c0.unk2c8_9 = id;
    func_ov018_0225fef8(id);
}
