#include "../game/ov000_shared.h"

extern void func_ov000_021bed68(void);
extern void func_ov000_021bed1c(void);
extern void func_ov000_021bef3c(u32 open);

void func_ov000_021bde80(void) {
    data_ov000_02271ddc.phase = 3;
    func_ov000_021bed68();
    func_ov000_021bed1c();
    data_ov000_02271ddc.unk74.rest = 0;
    func_ov000_021bef3c(0);
}
