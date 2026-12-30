#include "../game/main_shared.h"
extern Main_02019a88 *func_020198c8(void);
extern unsigned int func_02017ee8(Main_020192dc *arg0);
extern void func_02017f08(void);
extern void func_02019680(int a, u32 b);
extern int func_020187e8(void);
extern unsigned int func_02018820(void);
extern void func_02018808(int a);

void func_020149fc(Main_020192dc *arg0) {
    Main_02019a88 *work = func_020198c8();

    if (work->unk4b4 == 0 && work->unk480_24 && func_02017ee8(arg0) == 4 && work->unk484 < work->unk480_0) {
        arg0->unk10_8 = 1;
        func_02017f08();
        return;
    }
    if (work->unk4b4 == 1 && work->unk480_24 && func_02017ee8(arg0) == 4 && work->unk484 < work->unk480_0) {
        work->unk494_1 = 1;
        arg0->unk10_8 = 2;
        func_02019680(9, 1);
        return;
    }
    if (work->unk4b4 == 2 && work->unk480_24 && func_020187e8() == 10) {
        arg0->unk10_8 = 3;
        work->unk4ac = 0;
        return;
    }
    if (work->unk4b4 == 3 && work->unk480_24) {
        if (work->unk4b8 == 0) {
            work->unk4b8 = 3;
            return;
        }
        if (work->unk4b8 == 3) {
            if (func_02018820() == 0) {
                arg0->unk10_8 = 4;
                if (!work->unk488_0) {
                    work->unk4b8 = 1;
                }
                return;
            }
            arg0->unk10_8 = 5;
            return;
        }
        if (work->unk4b8 == 2 && func_020187e8() == 3) {
            arg0->unk10_8 = 6;
            work->unk4ac = 0;
            return;
        }
        if (work->unk4b8 == 1) {
            if (func_02018820() == 0) {
                arg0->unk10_8 = 7;
                return;
            }
            arg0->unk10_8 = 8;
            if (!work->unk488_0) {
                work->unk4b8 = 3;
                func_02018808(0);
            }
        }
        return;
    }
    if (work->unk4b4 == 4 && work->unk480_24 && func_020187e8() == 1) {
        arg0->unk10_8 = 9;
        return;
    }
    if (work->unk4b4 == 5 && work->unk480_24 && func_020187e8() == 8) {
        arg0->unk10_8 = 10;
        return;
    }
    if (work->unk4b4 == 6 && work->unk480_24) {
        if (work->unk4b8 == 0) {
            work->unk4b8 = 2;
        }
        if (work->unk4b8 == 2 && work->unk494_12) {
            arg0->unk10_8 = 11;
            arg0->unk4 = 1;
            work->unk494_14 = 1;
            work->unk4ac = 0;
            return;
        }
        if (work->unk4b8 == 1) {
            if (func_02018820() == 0) {
                arg0->unk10_8 = 12;
                return;
            }
            arg0->unk10_8 = 13;
        }
        return;
    }
    if (work->unk4b4 == 7 && work->unk480_24) {
        if (work->unk4b8 == 0) {
            work->unk4b8 = 2;
        }
        if (work->unk4b8 == 2 && func_020187e8() == 4) {
            arg0->unk10_8 = 14;
            work->unk4ac = 0;
            work->unk494_14 = 1;
            return;
        }
        if (work->unk4b8 == 1) {
            if (func_02018820() == 0) {
                arg0->unk10_8 = 15;
                return;
            }
            arg0->unk10_8 = 16;
        }
        return;
    }
    if (work->unk4b4 == 8 && work->unk480_24) {
        if (work->unk4b8 == 0) {
            work->unk4b8 = 3;
        }
        if (work->unk4b8 == 3 && func_020187e8() == 1) {
            arg0->unk10_8 = 17;
            return;
        }
        if (work->unk4b8 == 2) {
            arg0->unk10_8 = 18;
            work->unk4ac = 0;
            work->unk494_14 = 1;
            return;
        }
        if (work->unk4b8 == 1) {
            if (func_02018820() == 0) {
                arg0->unk10_8 = 19;
                return;
            }
            arg0->unk10_8 = 20;
        }
        return;
    }
    if (work->unk4b4 == 9 && work->unk480_24) {
        if (work->unk4b8 == 0) {
            work->unk4b8 = 2;
        }
        if (work->unk4b8 == 2 && func_020187e8() == 9) {
            work->unk4ac = 0;
            arg0->unk10_8 = 21;
            work->unk494_14 = 1;
            return;
        }
        if (work->unk4b8 == 1) {
            if (func_02018820() == 0) {
                arg0->unk10_8 = 22;
                return;
            }
            arg0->unk10_8 = 23;
        }
    }
}
