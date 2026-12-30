#include "game/main_shared.h"
extern Main_02019a88 *func_02019a88(void);
extern int func_02019af8(void);
extern unsigned int func_020189e0(void);
extern void func_02019208(int id);
extern void func_020180c8(void);
extern unsigned int func_02018b18(void);
extern unsigned int func_020180a8(Main_020192dc *arg0);
extern int func_02012ff4(void);

void func_020175d0(Main_020192dc *arg0) {
    Main_02019a88 *work = func_02019a88();

    if (work->unk4b4 == 0 && work->unk480_24) {
        if (work->unk4b8 == 0) {
            work->unk4b8 = 2;
        }
        if (work->unk4b8 == 2 && func_02019af8() == 4) {
            arg0->unk10_8 = 1;
            work->unk4ac = 0;
            return;
        }
        if (work->unk4b8 != 1) return;
        if (func_020189e0() == 0) {
            arg0->unk10_8 = 2;
        } else {
            arg0->unk10_8 = 3;
        }
    } else if (work->unk4b4 <= 1 && work->unk480_24 && (work->unk494_10 || work->unk494_11)) {
        if (work->unk4b8 == 0) {
            work->unk4b8 = 2;
        }
        if (work->unk4b8 == 2) {
            arg0->unk10_8 = 4;
            work->unk4ac = 0;
            arg0->unk4 = 1;
            work->unk494_11 = 1;
            work->unk494_14 = 1;
            if (!work->unk488_0) {
                func_02019208(0x21);
            }
        } else if (work->unk4b8 == 1) {
            if (func_020189e0() == 0) {
                arg0->unk10_8 = 5;
                arg0->unk4 = 0;
            } else {
                arg0->unk10_8 = 6;
            }
            if (!work->unk488_0) {
                work->unk494_11 = 0;
            }
            func_020180c8();
            work->unk490_1 = 1;
        }
        work->unk4b4 = 1;
    } else if (work->unk4b4 == 2 && work->unk480_24 && work->unk484 < work->unk480_0 && (work->unk494_10 || work->unk494_11)) {
        if (work->unk4b8 == 0) {
            work->unk4b8 = 2;
        }
        if (work->unk4b8 == 2) {
            arg0->unk10_8 = 7;
            work->unk4ac = 0;
            arg0->unk4 = 1;
            work->unk494_14 = 1;
            work->unk494_11 = 1;
        } else if (work->unk4b8 == 1) {
            if (func_020189e0() == 0) {
                arg0->unk10_8 = 8;
                arg0->unk4 = 0;
                if (!work->unk488_0) {
                    work->unk494_10 = 0;
                }
            } else {
                arg0->unk10_8 = 9;
            }
            if (!work->unk488_0) {
                work->unk494_11 = 0;
            }
            func_020180c8();
            work->unk490_1 = 0;
        }
    } else if (work->unk4b4 == 3 && work->unk480_24 && work->unk484 < work->unk480_0 && (work->unk494_9 || work->unk494_11)) {
        if (work->unk4b8 == 0) {
            work->unk4b8 = 2;
        }
        if (work->unk4b8 == 2) {
            arg0->unk10_8 = 10;
            work->unk4ac = 0;
            arg0->unk4 = 1;
            work->unk494_14 = 1;
            work->unk494_11 = 1;
            if (!work->unk488_0) {
                func_02019208(0x20);
            }
        } else if (work->unk4b8 == 1) {
            if (func_020189e0() == 0) {
                arg0->unk10_8 = 11;
                arg0->unk4 = 0;
            } else {
                arg0->unk10_8 = 12;
            }
            if (!work->unk488_0) {
                work->unk494_11 = 0;
            }
            func_020180c8();
        }
    } else if (work->unk4b4 == 4 && work->unk480_24) {
        if ((int)func_02018b18() < 8) return;
        if (func_020180a8(arg0) != 4) return;
        if (func_02012ff4() != 0) return;
        arg0->unk10_8 = 13;
        func_020180c8();
        work->unk494_8 = 1;
    }
}
