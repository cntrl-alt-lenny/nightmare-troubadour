#include "../game/ov000_shared.h"

void func_ov000_021c5824(Ov000_021c7b80 *arg0) {
    if (arg0->unk90 != 0) {
        func_02006c94(arg0->unk90);
    }
    if (arg0->unk94 != 0) {
        func_02006c94(arg0->unk94);
    }
    arg0->unk90 = 0;
    arg0->unk94 = 0;
}
