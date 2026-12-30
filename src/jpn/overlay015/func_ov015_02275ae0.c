#include "../game/ov000_shared.h"

extern Ov000Unk *data_ov015_0227fc78[4];
extern unsigned int func_ov000_021b6b04(Ov000Unk *obj);

int func_ov015_02275ae0(void) {
    int index = data_ov015_02280108.unk49C_0;
    Ov000Unk *obj = data_ov015_0227fc78[index];

    if (index == 0xff) {
        return 0;
    }
    return func_ov000_021b6b04(obj) == 1;
}
