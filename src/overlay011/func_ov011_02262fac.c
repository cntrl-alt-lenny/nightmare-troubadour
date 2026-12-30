#include "game/ov011_shared.h"

extern Ov011_0227996c data_ov011_0227996c;
extern Ov011_0227906c data_ov011_0227906c;

void func_ov011_02262fac(int value) {
    u16 id = value;

    data_ov011_0227996c.unkf4 = id;
    data_ov011_0227906c.unk14 = id;
}
