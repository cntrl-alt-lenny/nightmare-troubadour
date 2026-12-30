#include "../game/ov000_core.h"
#include "../game/ov015_shared.h"

extern Ov000Button data_ov015_022821f8[];

int func_ov015_02278aac(void) {
    Ov015Work *work = &data_ov015_02281348;
    u32 i;

    for (i = 0; i < 4; i++) {
        if (func_ov000_021b4380(&data_ov015_022821f8[i])) {
            return 0;
        }
    }
    return func_ov000_021b4380(&work->unkF00) == 0;
}
