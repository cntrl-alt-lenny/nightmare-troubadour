#include "game/ov000_core.h"
#include "game/ov015_shared.h"

extern Ov015Work data_ov015_0226a4a8;
extern Ov000Button data_ov015_0226b358[];
extern int func_ov000_021b6420(Ov000Button *item);

int func_ov015_02261abc(void) {
    Ov015Work *work = &data_ov015_0226a4a8;
    u32 i;

    for (i = 0; i < 4; i++) {
        if (func_ov000_021b6420(&data_ov015_0226b358[i])) {
            return 0;
        }
    }
    return func_ov000_021b6420(&work->unkF00) == 0;
}
