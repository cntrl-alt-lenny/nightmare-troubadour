#include "game/memory_clear.h"
#include "game/ov003_shared.h"
#include <nitro/g2.h>

int func_ov003_021b7a7c(Ov003_021bb224 *self, int shown) {
    self->unk64 = shown;
    if (self->unk64) {
        if (!self->unk70) {
            func_ov003_021b7570(self, 0);
        }
    } else {
        MI_CpuClearFast((char *)G2_GetBG3CharPtr() + 0x19e0, 0x2ac0);
        func_ov003_021b7460(self, 0);
    }
    return 1;
}
