#include "game/ov000_shared.h"

extern Ov000_0225d090 data_ov000_0225d090;
extern Ov000State data_ov000_0225d1d4;

extern void func_ov015_02265858(void);

int func_ov000_021c23b8(void) {
    Ov000State *script = &data_ov000_0225d1d4;

    if (data_ov000_0225d090.unk0) {
        return 1;
    }
    switch (script->unk4) {
    case 0:
        func_ov015_02265858();
        script->unk4++;
        break;
    case 1:
        return 1;
    }
    return 0;
}
