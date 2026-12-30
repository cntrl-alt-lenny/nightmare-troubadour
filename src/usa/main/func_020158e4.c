#include "../game/main_shared.h"
extern Main_02019a88 *func_020198c8(void);
extern unsigned int func_02018958(void);
extern unsigned int func_02017ee8(Main_020192dc *arg0);
extern void func_02017f08(void);
extern void func_02019680(int a, u32 b);
extern int func_02012e50(void);
extern unsigned int func_02018968(int index);
extern int func_02019938(void);
extern unsigned int func_02018820(void);

void func_020158e4(Main_020192dc *arg0) {
    Main_02019a88 *work = func_020198c8();

    if (work->unk4b4 == 0 && work->unk480_24 && work->unk484 < work->unk480_0 &&
        (int)func_02018958() >= 12 && func_02017ee8(arg0) == 4) {
        arg0->unk10_8 = 1;
        func_02017f08();
        work->unk490_2 = 1;
        func_02019680(6, 1);
    } else if (work->unk4b4 == 1 && work->unk480_24) {
        if (work->unk4b8 == 0) {
            work->unk4b8 = 4;
        }
        if (work->unk4b8 == 4 && work->unk484 < work->unk480_0 &&
            func_02017ee8(arg0) == 9 && func_02012e50() == 3) {
            arg0->unk10_8 = 2;
        } else if (work->unk4b8 == 3) {
            if (func_02018968(0) == 2) {
                arg0->unk10_8 = 0x6b;
            } else {
                arg0->unk10_8 = 0x6d;
            }
        } else if (work->unk4b8 == 2) {
            arg0->unk10_8 = 3;
        } else if (work->unk4b8 == 1) {
            arg0->unk10_8 = 4;
        }
    } else if (work->unk4b4 == 2 && work->unk480_24) {
        arg0->unk10_8 = 5;
        work->unk490_2 = 0;
        work->unk4b8 = 0;
        work->unk494_19 = 1;
        work->unk494_8 = 0;
        work->unk494_20 = 0;
    } else if (work->unk4b4 == 3 && work->unk480_24) {
        if (work->unk4b8 == 0) {
            work->unk4b8 = 2;
        }
        if (work->unk4b8 == 2 && func_02019938() == 0x23) {
            work->unk4ac = 0;
            work->unk494_14 = 2;
            arg0->unk10_8 = 6;
        } else if (work->unk4b8 == 1) {
            if (func_02018820() == 0) {
                arg0->unk10_8 = 7;
            } else {
                arg0->unk10_8 = 8;
            }
        }
    } else if (work->unk4b4 == 4 && work->unk480_24) {
        if (work->unk4b8 == 0) {
            work->unk4b8 = 2;
        }
        if (work->unk4b8 == 2 && func_02019938() == 0x24) {
            work->unk4ac = 0;
            work->unk494_14 = 2;
            arg0->unk10_8 = 9;
        } else if (work->unk4b8 == 1) {
            if (func_02018820() == 0) {
                arg0->unk10_8 = 10;
            } else {
                arg0->unk10_8 = 11;
            }
        }
    } else if (work->unk4b4 == 5 && work->unk480_24) {
        if (work->unk4b8 == 0) {
            work->unk4b8 = 2;
        }
        if (work->unk4b8 == 2 && func_02019938() == 0x25) {
            arg0->unk10_8 = 12;
            work->unk494_14 = 2;
            work->unk4ac = 0;
        } else if (work->unk4b8 == 1) {
            if (func_02018820() == 0) {
                arg0->unk10_8 = 13;
            } else {
                arg0->unk10_8 = 14;
            }
        }
    } else if (work->unk4b4 == 6 && work->unk480_24) {
        if (work->unk4b8 == 0) {
            work->unk4b8 = 2;
        }
        if (work->unk4b8 == 2 && func_02019938() == 0x26) {
            work->unk4ac = 0;
            work->unk494_14 = 2;
            arg0->unk10_8 = 15;
        } else if (work->unk4b8 == 1) {
            if (func_02018820() == 0) {
                arg0->unk10_8 = 16;
            } else {
                arg0->unk10_8 = 17;
            }
        }
    } else if (work->unk4b4 == 7 && work->unk480_24) {
        if (work->unk4b8 == 0) {
            work->unk4b8 = 2;
        }
        if (work->unk4b8 == 2 && func_02019938() == 0x27) {
            arg0->unk10_8 = 18;
            work->unk494_14 = 2;
            work->unk4ac = 0;
        } else if (work->unk4b8 == 1) {
            if (func_02018820() == 0) {
                arg0->unk10_8 = 19;
                work->unk490_5 = 1;
            } else {
                arg0->unk10_8 = 20;
            }
        }
    } else if (work->unk4b4 == 8 && work->unk480_24) {
        arg0->unk10_8 = 21;
        work->unk494_6 = 1;
    } else if (work->unk4b4 == 9 && work->unk480_24) {
        if (work->unk4b8 == 0) {
            work->unk4b8 = 2;
        }
        if (work->unk4b8 == 2) {
            arg0->unk10_8 = 22;
            work->unk494_14 = 2;
            work->unk4ac = 0;
        } else if (work->unk4b8 == 1) {
            if (func_02018820() == 0) {
                arg0->unk10_8 = 23;
            } else {
                arg0->unk10_8 = 24;
            }
        }
    } else if (work->unk4b4 == 10 && work->unk480_24) {
        if (work->unk4b8 == 0) {
            work->unk4b8 = 2;
        }
        if (work->unk4b8 == 2) {
            arg0->unk10_8 = 25;
            work->unk494_14 = 2;
            work->unk4ac = 0;
        } else if (work->unk4b8 == 1) {
            if (func_02018820() == 0) {
                arg0->unk10_8 = 26;
            } else {
                arg0->unk10_8 = 27;
            }
        }
    } else if (work->unk4b4 == 11 && work->unk480_24) {
        if (work->unk4b8 == 0) {
            work->unk4b8 = 2;
        }
        if (work->unk4b8 == 2) {
            work->unk4ac = 0;
            work->unk494_14 = 2;
            arg0->unk10_8 = 28;
        } else if (work->unk4b8 == 1) {
            if (func_02018820() == 0) {
                arg0->unk10_8 = 29;
            } else {
                arg0->unk10_8 = 30;
            }
        }
    } else if (work->unk4b4 == 12 && work->unk480_24) {
        if (work->unk4b8 == 0) {
            work->unk4b8 = 3;
        }
        if (work->unk4b8 == 3) {
            work->unk490_2 = 1;
            work->unk494_6 = 0;
            arg0->unk10_8 = 0x6c;
        } else if (work->unk4b8 == 2) {
            arg0->unk10_8 = 31;
        } else if (work->unk4b8 == 1) {
            arg0->unk10_8 = 32;
        }
    } else if (work->unk4b4 == 13 && work->unk480_24) {
        arg0->unk10_8 = 33;
    } else if (work->unk4b4 == 14 && work->unk480_24) {
        arg0->unk10_8 = 34;
        work->unk490_5 = 0;
        work->unk490_4 = 1;
    }
}
