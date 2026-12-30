#include "game/ov022_shared.h"

void func_ov022_0225f320(Ov022_0225f320 *arg0) {
    if (arg0->unk0 != 0) {
        func_02006d70(arg0->unk0);
    }
    if (arg0->unk4 != 0) {
        func_02006d70(arg0->unk4);
    }
    if (arg0->unk8 != 0) {
        func_02006d70(arg0->unk8);
    }
    arg0->unk0 = 0;
    arg0->unk4 = 0;
    arg0->unk8 = 0;
}
