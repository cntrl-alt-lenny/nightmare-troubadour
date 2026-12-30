#include "../game/ov000_shared.h"

int func_ov000_021c1538(void) {
    Ov000State *script = &data_ov000_02272024;

    if (script->unk0 != 0) {
        return script->unk0[script->unk8].unk0 == 0;
    } else {
        return 1;
    }
}
