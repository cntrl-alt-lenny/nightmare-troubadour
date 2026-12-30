#include "game/ov000_shared.h"

extern Ov015State data_ov015_0226b4a8;
extern Ov000Unk *data_ov015_0226b018[4];
extern unsigned int func_ov000_021b8cb0(Ov000Unk *obj);

int func_ov015_02260cd0(void) {
    int index = data_ov015_0226b4a8.unk49C_0;
    Ov000Unk *obj = data_ov015_0226b018[index];

    if (index == 0xff) {
        return 0;
    }
    return func_ov000_021b8cb0(obj) == 1;
}
