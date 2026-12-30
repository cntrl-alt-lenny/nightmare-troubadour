#include "../game/ov000_shared.h"

extern const u8 data_ov000_021c58b9[][2];
extern void func_ov000_021bc9cc(int a, int b, int c);

void func_ov000_021bdd90(int index, int arg1) {
    data_ov000_02273f9c.unk14_0 = 0;
    func_ov000_021bc9cc(index + 0x64, 0, arg1);
    data_ov000_02273f9c.unk14_12 = data_ov000_021c58b8[index].unk0;
    data_ov000_02273f9c.unk14_20 = data_ov000_021c58b9[index][0];
}
