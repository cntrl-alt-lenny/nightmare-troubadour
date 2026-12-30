#include "../game/ov021_shared.h"

void func_ov021_02279044(Ov021_02262028 *arg0) {
    if (arg0->unk18 != 0) {
        func_02006c94(arg0->unk18);
    }
    if (arg0->unk1c != 0) {
        func_02006c94(arg0->unk1c);
    }
    arg0->unk18 = 0;
    arg0->unk1c = 0;
}
