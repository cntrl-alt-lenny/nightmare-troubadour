#include "../game/ov022_shared.h"

extern void func_02006c64(void *arg0);

void func_ov022_0227436c(Ov022_02267e44Part2B40 *arg0) {
    if (arg0->unk90 != 0) {
        func_02006c64(arg0->unk90);
    }
    if (arg0->unk94 != 0) {
        func_02006c64(arg0->unk94);
    }
    arg0->unk90 = 0;
    arg0->unk94 = 0;
}
