#include <nitro/mi.h>
#include "../game/ov000_object.h"
#include "../game/ov000_shared.h"
#include "../game/ov011_work.h"

extern void func_ov000_021b926c(Ov000Object *self, Ov000Texture *value);
extern void func_ov000_021b9620(Ov000Object *self, u32 value);
extern void func_ov000_021b95e0(Ov000Object *self, u32 value);

void func_ov011_02276bc4(Ov011ObjectGroup *work) {
    Ov000Object *entry = work->unk0;
    u32 i;

    MI_CpuClear32(work, sizeof(Ov011ObjectGroup));
    for (i = 0; i < 4; i++, entry++) {
        func_ov000_021b926c((Ov000Object *)entry, 0);
        func_ov000_021b952c((Ov000Object *)entry, 0);
        func_ov000_021b9620((Ov000Object *)entry, 1);
        func_ov000_021b95e0((Ov000Object *)entry, 0);
    }
    work->unk370_17 = 0;
    work->unk370_21 = 15;
}
