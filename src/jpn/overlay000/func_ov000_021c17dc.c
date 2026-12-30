#include "../game/ov000_shared.h"

extern int func_ov000_021c19c0(int *args, int arg1, int arg2, int arg3);
extern void func_ov000_021c1c54(int count);

int func_ov000_021c17dc(int *args) {
    func_ov000_021c1c54(func_ov000_021c19c0(args, 4, 0, 0));
    data_ov000_02272034.unk0_1--;
    return 1;
}
