#include "../game/ov000_object.h"
#include "../game/ov000_shared.h"
#include "../game/ov011_shared.h"

extern int func_ov000_021b9040(Ov000Object *obj);
extern int func_ov000_021b8f24(Ov000_021bb0d0 *owner);

int func_ov011_0227f9b8(void) {
    Ov011_0227da00 *ptr = &data_ov011_02292660;
    Ov000_021bb0d0 *owner;
    u32 i;

    if (!ptr->unkc00_16) {
        return 0;
    }
    func_ov000_021b9040(&ptr->unk0);
    func_ov000_021b9040(&ptr->unkb20);
    func_ov000_021b9040(&ptr->unke0);
    owner = ptr->unk1d4;
    for (i = 0; i < 5; i++, owner++) {
        func_ov000_021b8f24(owner);
    }
    for (i = 0; i < 5; i++) {
        func_ov000_021b9040(&ptr->unk6ac[i].unk0);
    }
    return 1;
}
