#include "../game/main_shared.h"
#include <nitro/mi.h>



extern Main_02019a88 *func_02019880(void);
void func_02019038(void) {
    Main_02019a88 *work = func_02019880();
    u32 i;

    MI_CpuClear32(work, sizeof(*work));
    for (i = 0; i < 40; i++) {
        work->entries[i].unkc = -1;
    }
    work->unk47c_0 = 1;
    work->unk4a0 = 0x100000;
    work->unk49c = work->unk4a0;
    work->unk4b4 = 0;
    work->unk4bc = 0;
    work->unk4b8 = 0;
    work->word480 |= 0x1000000;
    work->unk494 |= 0x80;
}
