#include "game/main_shared.h"
#include "game/shared_scene.h"

extern Main_02019a88 *func_02019a88(void);
extern int func_020189a8(void);
extern unsigned int func_ov000_021c0988(void);
extern void func_02018080(int arg0, int arg1);
extern void func_020189c8(int a);
extern unsigned int func_020189e0(void);

void func_02014774(Main_020192dc *arg0) {
    Main_02019a88 *work = func_02019a88();

    if (work->unk4b4 == 0 && work->unk480_24 && func_020189a8() == 4) {
        arg0->unk10_8 = 1;
    } else if (work->unk4b4 == 1 && work->unk480_24 && func_020189a8() == 1) {
        arg0->unk10_8 = 2;
    } else if (work->unk4b4 == 2 && work->unk480_24) {
        if (work->unk4b8 == 0) {
            work->unk4b8 = 3;
        }
        if (work->unk4b8 == 3 && func_020189a8() == 4) {
            arg0->unk10_8 = 3;
            work->unk4ac = 0;
            work->unk494_16 = 1;
        } else if (work->unk4b8 == 2) {
            if (func_ov000_021c0988() == 0) {
                func_02018080(2, 1);
                func_020189c8(0);
            } else {
                func_02018080(2, 3);
                func_020189c8(0);
            }
        } else if (work->unk4b8 == 1) {
            work->unk494_13 = 1;
            if (func_020189e0() == 0) {
                arg0->unk10_8 = 4;
                if (!work->unk488_0) {
                    arg0->unk4 = 0x400;
                }
            } else if (func_020189e0() == 2) {
                work->unk494_13 = 0;
                arg0->unk10_8 = 6;
            } else {
                arg0->unk10_8 = 5;
                if (!work->unk488_0) {
                    arg0->unk4 = 0x400;
                }
            }
        }
    } else if (work->unk4b4 == 3 && work->unk480_24) {
        if (work->unk4b8 == 0) {
            work->unk4b8 = 2;
        }
        if (work->unk4b8 == 2 && func_020189a8() == 7) {
            arg0->unk10_8 = 7;
            work->unk4ac = 0;
        } else if (work->unk4b8 == 1) {
            if (func_020189e0() == 0) {
                if (gSharedState.duelStep != 0) {
                    arg0->unk10_8 = 9;
                } else {
                    arg0->unk10_8 = 8;
                    if (!work->unk488_0) {
                        func_02018080(3, 3);
                        func_020189c8(0);
                    }
                }
            } else {
                work->unk494_13 = 1;
                arg0->unk10_8 = 10;
                if (!work->unk488_0) {
                    arg0->unk4 = 0x400;
                }
            }
        }
    } else if (work->unk4b4 == 4 && work->unk480_24) {
        arg0->unk10_8 = 11;
        arg0->unk4 = 0x800;
        work->unk494_7 = 1;
    } else if (work->unk4b4 == 5 && work->unk480_24) {
        arg0->unk10_8 = 12;
        work->unk490_6 = 1;
        arg0->unk4 = 0x1000;
        if (!work->unk488_0) {
            work->unk494_7 = 0;
        }
    }
}
