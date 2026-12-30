#include "../game/ov000_shared.h"

extern const u8 data_ov000_021c57bd[][2];
extern void func_ov000_021bc8d0(int a, int b, int c);

void func_ov000_021bdc94(int index, int arg1) {
    data_ov000_02271dbc.unk14_0 = 0;
    func_ov000_021bc8d0(index + 0x64, 0, arg1);
    data_ov000_02271dbc.unk14_12 = data_ov000_021c57bc[index].unk0;
    data_ov000_02271dbc.unk14_20 = data_ov000_021c57bd[index][0];
}
