#include "../game/ov000_shared.h"

extern void func_ov000_021bc9cc(int a, int b, int c);

void func_ov000_021bde04(int arg0, int arg1, int arg2) {
    func_ov000_021bc9cc(arg0, arg1, arg2);
    data_ov000_02273f9c.unk14_12 = (u8)arg0;
    data_ov000_02273f9c.unk14_20 = (u8)arg1;
}
