#include "game/ov015_shared.h"

extern Ov015_0226ba90 data_ov015_0226ba90;
extern u8 data_ov015_0226c0a0[];

void func_ov015_0226713c(void) {
    Ov015_0226ba90 *work = &data_ov015_0226ba90;

    if (work->unk640_9 != data_ov015_0226c0a0[work->unkBC4_17]) {
        work->unk640_18 = 1;
    }
}
