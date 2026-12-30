#include "../game/ov000_shared.h"
#include "../game/ov011_shared.h"

extern u32 func_ov000_021baee4(void);
extern void func_ov000_021bacb0(u32 value);
extern void func_ov000_021bbc78(int mode, int index, int arg2);
extern void func_ov000_021b96bc(int index);
extern int func_ov011_0227a38c(void);

void func_ov011_02277f08(void)
{
    Ov011_0226d06c *work = &data_ov011_02281ccc;
    int index = data_ov011_0228dccc.unk9f4_16 - 1;
    int mode = func_ov000_021bc77c(index)->unk0_0;
    u32 value;

    if (mode == 0) {
        mode = 1;
    }
    work->unkc9f0_4 = 1;
    value = func_ov000_021baee4();
    if (value != 0) {
        func_ov000_021bacb0(value);
    }
    func_ov000_021bbc78(mode, index, 0);
    func_ov000_021b96bc(index);
    func_ov011_0227a38c();
}
