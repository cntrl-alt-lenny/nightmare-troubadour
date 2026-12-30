#include "../game/ov001_shared.h"

extern int func_ov001_02277498(void *entry, int step);

void func_ov001_02276fe4(void) {
    Ov001_022631e8 *work = &data_ov001_0227a048;
    int i;
    int start;
    int end;

    if (data_ov001_02284048.unk364 >= 0x1a) {
        return;
    }
    start = work->unka364 * 5;
    end = (work->unka364 + 1) * 5;
    for (i = start; i < end; i++) {
        if (i < sizeof(work->unk3f50) / sizeof(work->unk3f50[0])) {
            func_ov001_02277498(&work->unk3f50[i], 1);
        }
    }
    for (i = start; i < end; i++) {
        if (i < sizeof(work->unk3f50) / sizeof(work->unk3f50[0])) {
            func_ov001_02277498(&work->unk3f50[i], 2);
        }
    }
    for (i = start - 5; i < start; i++) {
        if (i >= 0 && i < sizeof(work->unk3f50) / sizeof(work->unk3f50[0])) {
            func_ov001_02277498(&work->unk3f50[i], 3);
        }
    }
    work->unka364++;
}
