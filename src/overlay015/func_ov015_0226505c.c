#include "game/memory_clear.h"
#include "game/ov015_entry.h"

typedef unsigned int u32;

extern int func_ov015_0226509c(int frame, int arg1, int arg2);

int func_ov015_0226505c(Ov015_0226505c *self) {
    MI_CpuClear32(self, sizeof(*self));
    func_ov015_0226509c(0x14, 1, 0);
    return 1;
}
