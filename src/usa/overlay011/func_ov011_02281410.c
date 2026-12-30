#include "../game/ov011_shared.h"
#include <nitro/mi.h>
#include "../game/ov000_object.h"
#include "../game/ov000_shared.h"

extern void func_ov000_021b926c(Ov000Object *self, Ov000Texture *texture);
extern void func_ov000_021b9620(Ov000Object *self, u32 value);
extern void func_ov000_021b95e0(Ov000Object *self, u32 value);

void func_ov011_02281410(Ov011_0226a278 *work) {
    Ov000Object *entry = work->unk0;
    u32 i;

    MI_CpuClear32(work, sizeof(*work));
    for (i = 0; i < 4; i++, entry++) {
        func_ov000_021b926c(entry, 0);
        func_ov000_021b952c(entry, 0);
        func_ov000_021b9620(entry, 1);
        func_ov000_021b95e0(entry, 0);
    }
    work->unk370_21 = 15;
    work->unk370_1 = 1;
    work->unk370_5 = 1;
}
