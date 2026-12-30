#include "game/ov011_shared.h"
#include "game/ov000_shared.h"

void func_ov011_02262ca0(void) {
    int i;
    int j;

    for (i = 0; i < 4; i++) {
        for (j = 0; j < 25; j++) {
            func_ov000_021bb6b4(&data_ov011_0226d06c.unk0[i].unk0[j], 0);
        }
    }
}
