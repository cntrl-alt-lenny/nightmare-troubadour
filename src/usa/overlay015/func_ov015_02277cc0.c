#include "../game/ov000_shared.h"

extern Ov000Unk *data_ov015_02281eb8[4];
extern unsigned int func_ov000_021b6c04(Ov000Unk *obj);

int func_ov015_02277cc0(void) {
    int index = data_ov015_02282348.unk49C_0;
    Ov000Unk *obj = data_ov015_02281eb8[index];

    if (index == 0xff) {
        return 0;
    }
    return func_ov000_021b6c04(obj) == 1;
}
