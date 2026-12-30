#include "../game/ov000_shared.h"

extern void func_ov000_021bef3c(u32 open);

void func_ov000_021bdec4(void) {
    data_ov000_02271ddc.phase = 1;
    func_ov000_021bef3c(1);
}
