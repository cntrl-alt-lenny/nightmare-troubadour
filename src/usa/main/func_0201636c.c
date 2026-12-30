#include "../game/main_shared.h"
extern Main_02019a88 *func_020198c8(void);
extern int func_02012e50(void);
extern unsigned int func_02017ee8(Main_020192dc *arg0);
extern int func_020187e8(void);
extern unsigned int func_02018820(void);
extern void func_02018808(int a);
extern void func_02017ec0(int arg0, int arg1);
extern int rand(void);
extern void func_02017f08(void);

void func_0201636c(Main_020192dc *arg0) {
    Main_02019a88 *work = func_020198c8();

    if (work->unk4b4 == 0 && work->unk480_24 && work->unk484 < work->unk480_0) {
        if (work->unk4b8 == 0) {
            work->unk4b8 = 4;
        }
        if (work->unk4b8 == 4 && func_02012e50() == 0 && func_02017ee8(arg0) == 4) {
            arg0->unk10_8 = 1;
            work->unk494_4 = 1;
            return;
        }
        if (work->unk4b8 == 3) {
            arg0->unk10_8 = 0x75;
            return;
        }
        if (work->unk4b8 == 2 && func_02017ee8(arg0) == 9) {
            arg0->unk10_8 = 0x72;
            return;
        }
        if (work->unk4b8 != 1) {
            return;
        }
        arg0->unk10_8 = 2;
        return;
    }
    if (work->unk4b4 == 1 && work->unk480_24) {
        if (work->unk4b8 == 0) {
            work->unk4b8 = 2;
        }
        if (work->unk4b8 == 2 && func_020187e8() == 10) {
            work->unk4ac = 0;
            arg0->unk10_8 = 3;
            return;
        }
        if (work->unk4b8 == 1) {
            if (func_02018820() == 0) {
                arg0->unk10_8 = 4;
            } else {
                arg0->unk10_8 = 5;
            }
            if (!work->unk488_0) {
                func_02018808(0);
            }
        }
        return;
    }
    if (work->unk4b4 == 2 && work->unk480_24) {
        if (work->unk4b8 == 0) {
            work->unk4b8 = 4;
        }
        if (work->unk4b8 == 4 && func_020187e8() == 10) {
            arg0->unk10_8 = 6;
            work->unk4ac = 0;
            return;
        }
        if (work->unk4b8 == 3) {
            if (func_02018820() == 0) {
                arg0->unk10_8 = 7;
                if (!work->unk488_0) {
                    func_02018808(0);
                }
            } else {
                arg0->unk10_8 = 9;
                if (!work->unk488_0) {
                    func_02017ec0(2, 5);
                    func_02018808(0);
                }
            }
            return;
        }
        if (work->unk4b8 == 2 && func_020187e8() == 10) {
            arg0->unk10_8 = 6;
            work->unk4ac = 0;
            return;
        }
        if (work->unk4b8 == 1) {
            if (func_02018820() == 0) {
                arg0->unk10_8 = 8;
                if (!work->unk488_0) {
                    func_02018808(0);
                }
            } else {
                arg0->unk10_8 = 9;
                if (!work->unk488_0) {
                    func_02017ec0(2, 3);
                    func_02018808(0);
                }
                work->unk484 = 0;
            }
        }
        return;
    }
    if (work->unk4b4 == 3 && work->unk480_24) {
        if (work->unk4b8 == 0) {
            work->unk4b8 = 2;
            work->unk484 = 0;
        }
        if (work->unk4b8 == 2 && func_020187e8() == 40) {
            if (rand() * 100 / 32768 < 50 && work->unk484 < 2) {
                arg0->unk10_8 = 10;
                func_02018808(0);
                if (!work->unk488_0) {
                    work->unk4b8++;
                    work->unk484++;
                }
            } else {
                if (work->unk484 != 0) {
                    arg0->unk10_8 = 12;
                } else {
                    arg0->unk10_8 = 11;
                }
                if (!work->unk488_0) {
                    work->unk484++;
                }
                work->unk494_14 = 1;
                work->unk484 = 0;
                work->unk4ac = 0;
            }
            return;
        }
        if (work->unk4b8 == 1) {
            if (func_02018820() == 0) {
                arg0->unk10_8 = 13;
                func_02017f08();
                func_02017f08();
            } else {
                arg0->unk10_8 = 10;
                work->unk484 = 1;
                work->unk484++;
            }
            work->unk494_8 = 1;
            work->unk494_20 = 2;
        }
    }
}
