#include "game/ov011_shared.h"

/* Its own source declares no parameters, but it hands r0 and r1 on to
   func_ov000_021ba2b4(Ov000Object *, unsigned int). */
extern void func_ov000_021bb6b4(Ov000Object *obj, int value);

void func_ov011_02262ca0(void) {
    int i;
    int j;

    for (i = 0; i < 4; i++) {
        for (j = 0; j < 25; j++) {
            func_ov000_021bb6b4(&data_ov011_0226d06c.unk0[i].unk0[j], 0);
        }
    }
}
