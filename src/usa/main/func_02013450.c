#include "../game/main_shared.h"
extern Main_02019a88 *func_020198c8(void);
void func_02013450(void) {
    Main_02019a88 *work = func_020198c8();
    Main_020192dc *sub = &work->unk3c0;

    if (sub->unk4 == 1) {
        sub->unk4 = 1;
        if (work->unk494_23 == 0) {
            work->unk4ac = 1;
            work->unk494_23 = 0;
        }
    } else {
        sub->unkc = 0;
        work->unk4ac = 0;
        work->unk494_23 = 0;
    }
}
