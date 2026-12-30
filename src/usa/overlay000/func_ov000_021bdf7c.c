#include "../game/ov000_shared.h"

extern void func_ov000_021bee64(void);
extern void func_ov000_021bee18(void);
extern void func_ov000_021bf038(u32 open);

void func_ov000_021bdf7c(void) {
    data_ov000_02273fbc.phase = 3;
    func_ov000_021bee64();
    func_ov000_021bee18();
    data_ov000_02273fbc.unk74.rest = 0;
    func_ov000_021bf038(0);
}
