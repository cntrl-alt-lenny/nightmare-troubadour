#include "game/ov000_object.h"
#include "game/ov000_shared.h"
#include "game/ov011_shared.h"

extern Ov011_0227da00 data_ov011_0227da00;
extern int func_ov000_021bb1ec(Ov000Object *obj);
extern int func_ov000_021bb0d0(Ov000_021bb0d0 *owner);

int func_ov011_0226ad44(void) {
    Ov011_0227da00 *ptr = &data_ov011_0227da00;
    Ov000_021bb0d0 *owner;
    u32 i;

    if (!ptr->unkc00_16) {
        return 0;
    }
    func_ov000_021bb1ec(&ptr->unk0);
    func_ov000_021bb1ec(&ptr->unkb20);
    func_ov000_021bb1ec(&ptr->unke0);
    owner = ptr->unk1d4;
    for (i = 0; i < 5; i++, owner++) {
        func_ov000_021bb0d0(owner);
    }
    for (i = 0; i < 5; i++) {
        func_ov000_021bb1ec(&ptr->unk6ac[i].unk0);
    }
    return 1;
}
