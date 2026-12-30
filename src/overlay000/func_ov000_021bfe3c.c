#include "game/ov000_shared.h"

extern Ov000_0225cf3c data_ov000_0225cf3c;
extern const u8 data_ov000_021c7c14[][2];
extern const u8 data_ov000_021c7c15[][2];
extern void func_ov000_021bea78(int a, int b, int c);

void func_ov000_021bfe3c(int index, int arg1) {
    data_ov000_0225cf3c.unk14_0 = 0;
    func_ov000_021bea78(index + 0x64, 0, arg1);
    data_ov000_0225cf3c.unk14_12 = data_ov000_021c7c14[index][0];
    data_ov000_0225cf3c.unk14_20 = data_ov000_021c7c15[index][0];
}
