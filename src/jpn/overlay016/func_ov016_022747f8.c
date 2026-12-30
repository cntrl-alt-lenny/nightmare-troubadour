#include <nitro/mi.h>
#include <nitro/g2.h>
#include "../game/ov016_shared.h"

extern void func_ov000_021b6550(int arg0);
extern void func_ov000_021b6530(int arg0);

void func_ov016_022747f8(void) {
    Ov016Work *work = &data_ov016_0227dec0;

    MI_CpuClearFast(G2_GetBG2ScrPtr(), 0x800);
    if (work->unk890_24 != 0) {
        work->unk895 = 10;
        work->unk754 = 0;
        return;
    }
    work->unk895 = 8;
    func_ov000_021b6550(4);
    func_ov000_021b6530(0);
}
