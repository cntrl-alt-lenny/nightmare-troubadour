#include "game/ov003_shared.h"

extern int func_0201efbc(void *ptr);

int func_ov003_021b7e18(Ov003_021bb224 *arg0) {
    if (arg0->unk0 != 0) {
        func_0201efbc(arg0->unk0);
        arg0->unk0 = 0;
    }
    if (arg0->unk4 != 0) {
        func_0201efbc(arg0->unk4);
        arg0->unk4 = 0;
    }
    return 1;
}
