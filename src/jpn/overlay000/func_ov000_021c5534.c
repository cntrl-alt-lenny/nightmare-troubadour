#include "../game/ov000_shared.h"

void func_ov000_021c5534(Ov000_021c798c *arg0) {
    int i;

    if (arg0->unk0 != 0) {
        func_02006c64(arg0->unk0);
    }
    arg0->unk0 = 0;
    if (arg0->unk4[0] != 0) {
        func_02006c64(arg0->unk4[0]);
    }
    arg0->unk4[0] = 0;
    if (arg0->unk4[1] != 0) {
        func_02006c64(arg0->unk4[1]);
    }
    arg0->unk4[1] = 0;
    for (i = 0; i < 3; i++) {
        if (arg0->unkC[i] != 0) {
            func_02006c64(arg0->unkC[i]);
        }
        arg0->unkC[i] = 0;
    }
}
