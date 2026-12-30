#include "game/ov000_object.h"
#include "game/ov011_shared.h"

extern Ov011_0227b6c8 data_ov011_0227b6c8;
extern void func_ov000_021bb57c(Ov000Object *obj);

void func_ov011_022679f4(void) {
    Ov011_0227b6c8 *ptr = &data_ov011_0227b6c8;
    u32 i;

    for (i = 0; i < 6; i++) {
        func_ov000_021bb57c(&ptr->unk1d88[i]);
    }
}
