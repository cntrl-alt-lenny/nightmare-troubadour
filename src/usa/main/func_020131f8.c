#include "../game/main_shared.h"

extern unsigned int func_02018820(void);
extern int func_02018480(int arg0);
extern int func_ov000_021c1f00(int row, int column);
extern int func_020135dc(int arg0, int arg1);

void func_020131f8(Main_020192dc *arg0) {
    int row = arg0->unk10;
    int kind = func_02018820();

    if (kind == 2) {
        arg0->unk0 = func_ov000_021c1f00(row, func_02018480(row) <= 3 ? 0x17 : 0x18);
    } else {
        arg0->unk0 = func_020135dc(row, kind + 1);
    }
}
