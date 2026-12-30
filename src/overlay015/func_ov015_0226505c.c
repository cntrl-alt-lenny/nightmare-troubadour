#include "game/memory_clear.h"

typedef unsigned int u32;

typedef struct {
    u32 unk0[7];
} UnkStruct;

extern int func_ov015_0226509c(int frame, int arg1, int arg2);

int func_ov015_0226505c(UnkStruct *self) {
    MI_CpuClear32(self, sizeof(*self));
    func_ov015_0226509c(0x14, 1, 0);
    return 1;
}
