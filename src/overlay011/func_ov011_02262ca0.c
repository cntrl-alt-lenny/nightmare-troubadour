#include "game/ov000_object.h"

typedef struct {
    Ov000Object unk0[25];
    char pad157c[0x10];
} Ov011Row;

extern Ov011Row data_ov011_0226d06c[4];

/* Its own source declares no parameters, but it hands r0 and r1 on to
   func_ov000_021ba2b4(Ov000Object *, unsigned int). */
extern void func_ov000_021bb6b4(Ov000Object *obj, unsigned int value);

void func_ov011_02262ca0(void) {
    int i;
    int j;

    for (i = 0; i < 4; i++) {
        for (j = 0; j < 25; j++) {
            func_ov000_021bb6b4(&data_ov011_0226d06c[i].unk0[j], 0);
        }
    }
}
