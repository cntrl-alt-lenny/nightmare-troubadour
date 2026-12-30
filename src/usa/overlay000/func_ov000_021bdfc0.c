#include "../game/ov000_shared.h"

extern void func_ov000_021bf038(u32 open);

void func_ov000_021bdfc0(void) {
    data_ov000_02273fbc.phase = 1;
    func_ov000_021bf038(1);
}
