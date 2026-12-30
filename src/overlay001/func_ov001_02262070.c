#include "game/ov000_object.h"
#include "game/ov001_shared.h"

extern Ov001_022631e8 data_ov001_022631e8;
/* The definition is a bare forwarder; its callers pass an object and a value. */
extern void func_ov000_021bb6b4(Ov000Object *obj, int value);

void func_ov001_02262070(void) {
    Ov001_022631e8 *work = &data_ov001_022631e8;
    u32 i;

    for (i = 0; i < 0x6e; i++) {
        work->unk3f50[i].unke4 = 1;
        func_ov000_021bb6b4((Ov000Object *)&work->unk3f50[i], 0);
    }
    work->unka364 = 0;
}
