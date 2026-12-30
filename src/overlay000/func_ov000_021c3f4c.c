#include "game/ov000_shared.h"
#include <nitro/mi.h>
#include "game/save.h"

extern void func_ov000_021c40b4(int language);

void func_ov000_021c3f4c(void) {
    MI_CpuClear32(&data_ov000_0225d1d4, sizeof(data_ov000_0225d1d4));
    data_ov000_0225d1d4.firstBit = 1;
    func_ov000_021c40b4(gSave.language);
}
