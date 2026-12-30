#include "../game/ov000_shared.h"

extern void func_ov015_0227a6e8(void);

int func_ov000_021c0228(void) {
    Ov000State *script = &data_ov000_02272024;

    if (data_ov000_02271f10.unk0) {
        return 1;
    }
    switch (script->unk4) {
    case 0:
        func_ov015_0227a6e8();
        script->unk4++;
        break;
    case 1:
        return 1;
    }
    return 0;
}
