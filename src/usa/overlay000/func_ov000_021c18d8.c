#include "../game/ov000_shared.h"

extern int func_ov000_021c1abc(int *args, int arg1, int arg2, int arg3);
extern void func_ov000_021c1d50(int count);

int func_ov000_021c18d8(int *args) {
    func_ov000_021c1d50(func_ov000_021c1abc(args, 4, 0, 0));
    data_ov000_02274214.unk0_1--;
    return 1;
}
