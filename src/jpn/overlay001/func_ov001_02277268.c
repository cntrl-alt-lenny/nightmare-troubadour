#include "../game/ov001_shared.h"
#include "../game/ov000_curve.h"

void func_ov001_02277268(void) {
    Ov001_022631e8 *work = &data_ov001_02277e48;
    int index = data_ov001_02281e48.unk370 - 1;
    u32 count;

    work->unkbe98 = index == 0 ? 0xf : 0x1e;
    count = work->unkbe98;
    if (count > 6) {
        func_ov000_021b4b2c(&work->scroll, 0xf0, 0x10, 0x10, 0x8e, 0xc, 0x18, count, 6);
    } else {
        work->scroll.active = 0;
    }
    work->unkbe8c = -1;
}
