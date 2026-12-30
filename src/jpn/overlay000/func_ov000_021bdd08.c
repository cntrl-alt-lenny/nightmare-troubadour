#include "../game/ov000_shared.h"

extern void func_ov000_021bc8d0(int a, int b, int c);

void func_ov000_021bdd08(int arg0, int arg1, int arg2) {
    func_ov000_021bc8d0(arg0, arg1, arg2);
    data_ov000_02271dbc.unk14_12 = (u8)arg0;
    data_ov000_02271dbc.unk14_20 = (u8)arg1;
}
