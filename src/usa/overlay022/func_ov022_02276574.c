#include "../game/ov022_shared.h"

extern void func_02006c94(void *arg0);

void func_ov022_02276574(Ov022_02267e44Part2B40 *arg0) {
    if (arg0->unk90 != 0) {
        func_02006c94(arg0->unk90);
    }
    if (arg0->unk94 != 0) {
        func_02006c94(arg0->unk94);
    }
    arg0->unk90 = 0;
    arg0->unk94 = 0;
}
