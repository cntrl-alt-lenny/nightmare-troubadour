#include "../game/ov000_object.h"
#include "../game/ov011_shared.h"

extern void func_ov000_021b94d0(Ov000Object *obj);

void func_ov011_0227e9e4(void) {
    Ov011_0227b6c8 *ptr = &data_ov011_02292508;
    u32 i;

    for (i = 0; i < 6; i++) {
        func_ov000_021b94d0(&ptr->unk1d88[i]);
    }
}
