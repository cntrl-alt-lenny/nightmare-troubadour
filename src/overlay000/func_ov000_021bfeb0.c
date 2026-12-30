#include "game/ov000_shared.h"

extern Ov000_0225cf3c data_ov000_0225cf3c;
extern void func_ov000_021bea78(int a, int b, int c);

void func_ov000_021bfeb0(int arg0, int arg1, int arg2) {
    func_ov000_021bea78(arg0, arg1, arg2);
    data_ov000_0225cf3c.unk14_12 = (u8)arg0;
    data_ov000_0225cf3c.unk14_20 = (u8)arg1;
}
