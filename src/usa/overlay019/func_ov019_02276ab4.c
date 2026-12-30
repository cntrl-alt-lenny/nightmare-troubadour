#include "../game/ov019_shared.h"

extern void func_02006c94(void *arg0);

void func_ov019_02276ab4(Ov019_0225fb00 *arg0) {
    int i;

    if (arg0->unk0 != 0) {
        func_02006c94(arg0->unk0);
    }
    arg0->unk0 = 0;
    if (arg0->unk4[0] != 0) {
        func_02006c94(arg0->unk4[0]);
    }
    arg0->unk4[0] = 0;
    if (arg0->unk4[1] != 0) {
        func_02006c94(arg0->unk4[1]);
    }
    arg0->unk4[1] = 0;
    for (i = 0; i < 3; i++) {
        if (arg0->unkC[i] != 0) {
            func_02006c94(arg0->unkC[i]);
        }
        arg0->unkC[i] = 0;
    }
}
