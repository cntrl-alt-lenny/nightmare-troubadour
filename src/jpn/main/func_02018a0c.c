#include "../game/main_shared.h"
extern Main_02019a88 *func_02019880(void);
extern unsigned char data_0205fe20[];
extern void func_02018a94(int count);

void func_02018a0c(int arg0) {
    Main_02019a88 *work = func_02019880();
    unsigned int limit = data_0205fe20[work->unk4b0];

    if (work->unk4b8 > 1) {
        work->unk4b8--;
    } else {
        work->unk4b8 = 0;
        if (work->unk4bc == 0) {
            if (work->unk4b4 + arg0 < limit) {
                work->unk4b4 += arg0;
            } else {
                func_02018a94(1);
                work->unk4b4 = 0;
            }
        }
    }
    work->word480 |= 0x1000000;
}
