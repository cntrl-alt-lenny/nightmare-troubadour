#include "../game/ov019_shared.h"

extern void func_02006c64(void *arg0);

void func_ov019_02274b00(Ov019_0225fd68 *arg0) {
    if (arg0->unk90 != 0) {
        func_02006c64(arg0->unk90);
    }
    if (arg0->unk94 != 0) {
        func_02006c64(arg0->unk94);
    }
    arg0->unk90 = 0;
    arg0->unk94 = 0;
}
