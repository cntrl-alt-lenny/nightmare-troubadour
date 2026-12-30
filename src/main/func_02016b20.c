#include "game/main_shared.h"
extern Main_02019a88 *func_02019a88(void);
extern void func_02019840(int a, unsigned int b);
extern int func_020189a8(void);
extern unsigned int func_020189e0(void);
extern unsigned int func_020180a8(Main_020192dc *arg0);
extern void func_020180c8(void);

void func_02016b20(Main_020192dc *arg0) {
    Main_02019a88 *work = func_02019a88();

    if (work->unk4b4 == 0 && work->unk480_24) {
        arg0->unk10_8 = 1;
        work->unk494_3 = 1;
        func_02019840(4, 1);
        return;
    }
    if (work->unk4b4 == 1 && work->unk480_24) {
        if (work->unk4b8 == 0) {
            work->unk4b8 = 2;
        }
        if (work->unk4b8 == 2 && func_020189a8() == 12) {
            work->unk4ac = 0;
            arg0->unk10_8 = 2;
            work->unk494_14 = 1;
            return;
        }
        if (work->unk4b8 != 1) {
            return;
        }
        if (func_020189e0() == 0) {
            arg0->unk10_8 = 3;
            return;
        }
        arg0->unk10_8 = 4;
        return;
    }
    if (work->unk4b4 != 2) {
        return;
    }
    if (!work->unk480_24) {
        return;
    }
    if (func_020180a8(arg0) != 4) {
        return;
    }
    arg0->unk10_8 = 5;
    func_020180c8();
    func_02019840(5, 1);
}
