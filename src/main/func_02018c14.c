#include "game/main_shared.h"
extern Main_02019a88 *func_02019a88(void);
extern unsigned char data_02060b4c[];
extern void func_02018c9c(int count);

void func_02018c14(int arg0) {
    Main_02019a88 *work = func_02019a88();
    unsigned int limit = data_02060b4c[work->unk4b0];

    if (work->unk4b8 > 1) {
        work->unk4b8--;
    } else {
        work->unk4b8 = 0;
        if (work->unk4bc == 0) {
            if (work->unk4b4 + arg0 < limit) {
                work->unk4b4 += arg0;
            } else {
                func_02018c9c(1);
                work->unk4b4 = 0;
            }
        }
    }
    work->word480 |= 0x1000000;
}
