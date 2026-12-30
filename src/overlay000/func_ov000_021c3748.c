#include "game/ov000_shared.h"

extern Ov000State data_ov000_0225d1d4;

int func_ov000_021c3748(void) {
    Ov000State *script = &data_ov000_0225d1d4;

    if (script->unk0 != 0) {
        return script->unk0[script->unk8].unk0 == 0;
    } else {
        return 1;
    }
}
