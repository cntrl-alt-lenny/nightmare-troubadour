#include "game/ov015_shared.h"

extern Ov015_0226b9c4 data_ov015_0226b9c4;

int func_ov015_022658f0(void) {
    Ov015_0226b9c4 *work = &data_ov015_0226b9c4;

    if (work->unk68_19 != 0 && work->unk68_19 != 0x40) {
        return 1;
    }
    return 0;
}
