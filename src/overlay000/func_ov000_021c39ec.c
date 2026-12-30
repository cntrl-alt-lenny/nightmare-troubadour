#include "game/ov000_shared.h"

extern Ov000_0225d1ec data_ov000_0225d1ec;
extern int func_ov000_021c3bd0(int *args, int arg1, int arg2, int arg3);
extern void func_ov000_021c3e64(int count);

int func_ov000_021c39ec(int *args) {
    func_ov000_021c3e64(func_ov000_021c3bd0(args, 4, 0, 0));
    data_ov000_0225d1ec.unk0_1--;
    return 1;
}
