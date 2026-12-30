#include "../game/main_shared.h"
extern Main_02019a88 *func_020198c8(void);
extern int func_020187e8(void);
extern void func_02017f08(void);
extern unsigned int func_02018820(void);
extern unsigned int func_02017ee8(Main_020192dc *arg0);

void func_02016b14(Main_020192dc *arg0) {
    Main_02019a88 *work = func_020198c8();

    if (work->unk4b4 == 0 && work->unk480_24) {
        arg0->unk10_8 = 1;
        work->unk490_0 = 0;
        work->unk494_20 = 1;
        work->unk494_19 = 1;
        return;
    }
    if (work->unk4b4 == 1 && work->unk480_24 && func_020187e8() == 0x31) {
        arg0->unk10_8 = 2;
        return;
    }
    if (work->unk4b4 == 2 && work->unk480_24 && func_020187e8() == 4) {
        arg0->unk10_8 = 3;
        return;
    }
    if (work->unk4b4 == 3 && work->unk480_24 && func_020187e8() == 0x31) {
        arg0->unk10_8 = 4;
        return;
    }
    if (work->unk4b4 == 4 && work->unk480_24 && func_020187e8() == 1) {
        arg0->unk10_8 = 5;
        func_02017f08();
        work->unk490_7 = 1;
        return;
    }
    if (work->unk4b4 == 5 && work->unk480_24 && func_020187e8() == 0x3b) {
        arg0->unk10_8 = 6;
        func_02017f08();
        work->unk490_7 = 0;
        return;
    }
    if (work->unk4b4 == 6 && work->unk480_24 && func_020187e8() == 0x31) {
        arg0->unk10_8 = 7;
        func_02017f08();
        work->unk490_3 = 1;
        return;
    }
    if (work->unk4b4 == 7 && work->unk480_24) {
        if (work->unk4b8 == 0) {
            work->unk4b8 = 4;
        }
        if (work->unk4b8 == 4) {
            arg0->unk10_8 = 8;
            func_02017f08();
            return;
        }
        if (work->unk4b8 == 3) {
            arg0->unk10_8 = 0x6f;
            return;
        }
        if (work->unk4b8 == 2) {
            work->unk4ac = 0;
            arg0->unk10_8 = 9;
            work->unk494_14 = 1;
            return;
        }
        if (work->unk4b8 != 1) return;
        if (func_02018820() == 0) {
            work->unk490_3 = 0;
            work->unk494_19 = 0;
            arg0->unk10_8 = 0xa;
            func_02017f08();
            return;
        }
        arg0->unk10_8 = 0xb;
        return;
    }
    if (work->unk4b4 != 8) return;
    if (!work->unk480_24) return;
    if (func_02017ee8(arg0) != 4) return;
    if (work->unk484 >= work->unk480) return;
    arg0->unk10_8 = 0xc;
    func_02017f08();
    work->unk494_20 = 0;
}
