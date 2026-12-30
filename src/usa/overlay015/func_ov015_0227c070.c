#include <nitro/mi.h>
#include "../game/ov015_entry.h"

typedef unsigned int u32;

extern int func_ov015_0227c0b0(int frame, int arg1, int arg2);

int func_ov015_0227c070(Ov015_0226505c *self) {
    MI_CpuClear32(self, sizeof(*self));
    func_ov015_0227c0b0(0x14, 1, 0);
    return 1;
}
