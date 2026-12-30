#include "game/memory_clear.h"

typedef unsigned int u32;

extern int func_020261f4(void);
extern u32 data_021aab34[0x1d8];

int func_02026a50(void) {
    MI_CpuClear32(data_021aab34, sizeof(data_021aab34));
    func_020261f4();
    return 1;
}
