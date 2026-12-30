#include "../game/ov000_shared.h"

extern void func_ov015_0227c894(void);

int func_ov000_021c0390(void) {
    Ov000State *script = &data_ov000_02274204;

    if (data_ov000_022740f0.unk0) {
        return 1;
    }
    switch (script->unk4) {
    case 0:
        func_ov015_0227c894();
        script->unk4++;
        break;
    case 1:
        return 1;
    }
    return 0;
}
