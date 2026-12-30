#include "../game/ov011_shared.h"
#include "../game/ov000_shared.h"

void func_ov011_02277ae0(void) {
    int i;
    int j;

    for (i = 0; i < 4; i++) {
        for (j = 0; j < 25; j++) {
            func_ov000_021b9508(&data_ov011_02281ccc.unk0[i].unk0[j], 0);
        }
    }
}
