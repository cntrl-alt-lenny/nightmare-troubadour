#include <nitro/g2.h>
#include <nitro/mi.h>
#include "../game/ov010_shared.h"

extern int func_ov010_021bcab0(Ov010_021bf204 *arg0, int arg1);

typedef struct Script Script;

int func_ov010_021bceb0(Ov010_021bf204 *self, int value) {
    self->unk74 = value;
    if (self->unk74 != 0) {
        func_ov010_021bcab0(self, 0);
    } else {
        char *base = (char *)G2_GetBG3CharPtr() + 0x1b20;
        MI_CpuClearFast(base, 0x2ac0);
    }
    return 1;
}
