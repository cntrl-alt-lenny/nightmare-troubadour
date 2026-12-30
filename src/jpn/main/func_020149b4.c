#include "../game/main_shared.h"
extern Main_02019a88 *func_02019880(void);
extern unsigned int func_02017ea0(Main_020192dc *arg0);
extern void func_02017ec0(void);
extern void func_02019638(int a, u32 b);
extern int func_020187a0(void);
extern unsigned int func_020187d8(void);
extern void func_020187c0(int a);

void func_020149b4(Main_020192dc *arg0) {
    Main_02019a88 *work = func_02019880();

    if (work->unk4b4 == 0 && work->unk480_24 && func_02017ea0(arg0) == 4 && work->unk484 < work->unk480_0) {
        arg0->unk10_8 = 1;
        func_02017ec0();
        return;
    }
    if (work->unk4b4 == 1 && work->unk480_24 && func_02017ea0(arg0) == 4 && work->unk484 < work->unk480_0) {
        work->unk494_1 = 1;
        arg0->unk10_8 = 2;
        func_02019638(9, 1);
        return;
    }
    if (work->unk4b4 == 2 && work->unk480_24 && func_020187a0() == 10) {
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
            if (func_020187d8() == 0) {
                arg0->unk10_8 = 4;
                if (!work->unk488_0) {
                    work->unk4b8 = 1;
                }
                return;
            }
            arg0->unk10_8 = 5;
            return;
        }
        if (work->unk4b8 == 2 && func_020187a0() == 3) {
            arg0->unk10_8 = 6;
            work->unk4ac = 0;
            return;
        }
        if (work->unk4b8 == 1) {
            if (func_020187d8() == 0) {
                arg0->unk10_8 = 7;
                return;
            }
            arg0->unk10_8 = 8;
            if (!work->unk488_0) {
                work->unk4b8 = 3;
                func_020187c0(0);
            }
        }
        return;
    }
    if (work->unk4b4 == 4 && work->unk480_24 && func_020187a0() == 1) {
        arg0->unk10_8 = 9;
        return;
    }
    if (work->unk4b4 == 5 && work->unk480_24 && func_020187a0() == 8) {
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
            if (func_020187d8() == 0) {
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
        if (work->unk4b8 == 2 && func_020187a0() == 4) {
            arg0->unk10_8 = 14;
            work->unk4ac = 0;
            work->unk494_14 = 1;
            return;
        }
        if (work->unk4b8 == 1) {
            if (func_020187d8() == 0) {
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
        if (work->unk4b8 == 3 && func_020187a0() == 1) {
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
            if (func_020187d8() == 0) {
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
        if (work->unk4b8 == 2 && func_020187a0() == 9) {
            work->unk4ac = 0;
            arg0->unk10_8 = 21;
            work->unk494_14 = 1;
            return;
        }
        if (work->unk4b8 == 1) {
            if (func_020187d8() == 0) {
                arg0->unk10_8 = 22;
                return;
            }
            arg0->unk10_8 = 23;
        }
    }
}
