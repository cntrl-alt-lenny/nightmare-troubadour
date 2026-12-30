#include "game/ov001_shared.h"

extern Ov001_0226d1e8 data_ov001_0226d1e8;
extern Ov001_022631e8 data_ov001_022631e8;
extern void func_ov000_021b6ccc(void *list, int b, int c, int d, int e, int f, int g, u32 h, int i);

void func_ov001_02262544(void) {
    Ov001_022631e8 *work = &data_ov001_022631e8;
    int index = data_ov001_0226d1e8.unk370 - 1;
    u32 count;

    work->unkbe98 = index == 0 ? 0xf : 0x1e;
    count = work->unkbe98;
    if (count > 6) {
        func_ov000_021b6ccc(&work->unk188_, 0xf0, 0x10, 0x10, 0x8e, 0xc, 0x18, count, 6);
    } else {
        work->unk188_.unk0_0 = 0;
    }
    work->unkbe8c = -1;
}
