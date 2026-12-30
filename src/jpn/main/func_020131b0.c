#include "../game/main_shared.h"

extern unsigned int func_020187d8(void);
extern int func_02018438(int arg0);
extern int func_ov000_021c1e04(int row, int column);
extern int func_02013594(int arg0, int arg1);

void func_020131b0(Main_020192dc *arg0) {
    int row = arg0->unk10;
    int kind = func_020187d8();

    if (kind == 2) {
        arg0->unk0 = func_ov000_021c1e04(row, func_02018438(row) <= 3 ? 0x17 : 0x18);
    } else {
        arg0->unk0 = func_02013594(row, kind + 1);
    }
}
