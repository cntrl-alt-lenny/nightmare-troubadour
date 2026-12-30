#include "../game/ov000_shared.h"
#include "../game/ov011_shared.h"

extern u32 func_ov000_021bafe4(void);
extern void func_ov000_021badb0(u32 value);
extern void func_ov000_021bbd74(int mode, int index, int arg2);
extern void func_ov000_021b97bc(int index);
extern int func_ov011_0227c56c(void);

void func_ov011_0227a0e8(void)
{
    Ov011_0226d06c *work = &data_ov011_02283eac;
    int index = data_ov011_0228feac.unk9f4_16 - 1;
    int mode = func_ov000_021bc878(index)->unk0_0;
    u32 value;

    if (mode == 0) {
        mode = 1;
    }
    work->unkc9f0_4 = 1;
    value = func_ov000_021bafe4();
    if (value != 0) {
        func_ov000_021badb0(value);
    }
    func_ov000_021bbd74(mode, index, 0);
    func_ov000_021b97bc(index);
    func_ov011_0227c56c();
}
