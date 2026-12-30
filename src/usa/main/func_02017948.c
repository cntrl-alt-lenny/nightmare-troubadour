#include "../game/main_shared.h"
extern Main_02019a88 *func_020198c8(void);
extern unsigned int func_02017ee8(Main_020192dc *arg0);
extern void func_02019680(int a, u32 b);
extern void func_02017ec0(int arg0, int arg1);
extern void func_02017e9c(void);
extern int func_02018844(int id, int result);
extern unsigned int func_02018958(void);
extern void func_02018a54(int arg0);
extern int func_020187e8(void);
extern int func_02012e50(void);
extern void func_02017f08(void);

void func_02017948(Main_020192dc *arg0) {
    Main_02019a88 *work = func_020198c8();

    if (work->unk4b4 == 0) {
        arg0->unk10_8 = 1;
        return;
    }
    if (work->unk4b4 == 1 && work->unk480_24) {
        arg0->unk10_8 = 2;
        work->unk494_7 = 0;
        return;
    }
    if (work->unk4b4 == 2 && work->unk480_24) {
        if (work->unk4b8 == 0) {
            work->unk4b8 = 2;
        }
        if (work->unk4b8 == 2 && func_02017ee8(arg0) == 4) {
            arg0->unk10_8 = 3;
            return;
        }
        arg0->unk10_8 = 0x75;
        return;
    }
    if (work->unk4b4 == 3 && work->unk480_24) {
        if (work->unk4b8 == 0) {
            work->unk4b8 = 8;
        }
        if (work->unk4b8 == 8 && func_02017ee8(arg0) == 9) {
            arg0->unk10_8 = 0x65;
            return;
        }
        if (work->unk4b8 == 7) {
            arg0->unk10_8 = 4;
            return;
        }
        if (work->unk4b8 == 6) {
            arg0->unk10_8 = 5;
            return;
        }
        if (work->unk4b8 == 5) {
            arg0->unk10_8 = 6;
            return;
        }
        if (work->unk4b8 == 4) {
            arg0->unk10_8 = 7;
            return;
        }
        if (work->unk4b8 == 3) {
            arg0->unk10_8 = 8;
            return;
        }
        if (work->unk4b8 == 2) {
            arg0->unk10_8 = 9;
            return;
        }
        if (work->unk4b8 == 1 && func_02017ee8(arg0) == 3) {
            arg0->unk10_8 = 0x75;
            work->unk490 |= 1;
        }
        return;
    }
    if (work->unk4b4 == 4 && work->unk480_24) {
        if (work->unk4b8 == 0) {
            work->unk4b8 = 4;
        }
        if (work->unk4b8 == 4 && func_02017ee8(arg0) == 9) {
            arg0->unk10_8 = 0x69;
            func_02019680(1, 1);
            func_02019680(2, 1);
            return;
        }
        if (work->unk4b8 == 3) {
            arg0->unk10_8 = 10;
            return;
        }
        if (work->unk4b8 == 2) {
            work->unk490 &= ~1;
            func_02017ec0(4, 1);
            func_02017e9c();
            return;
        }
        if (work->unk4b8 == 1 && func_02018844(2, 0) >= 1 && func_02018844(4, 0) >= 1 &&
            func_02018844(0x13, 0) >= 1 && func_02018844(0x19, 0) >= 1 &&
            func_02018844(0x28, 0) >= 1 && (int)func_02018958() >= 4) {
            func_02018a54(1);
        }
        return;
    }
    if (work->unk4b4 == 5 && work->unk480_24 && func_020187e8() == 1) {
        arg0->unk10_8 = 11;
        work->unk490 &= ~1;
        return;
    }
    if (work->unk4b4 == 6 && work->unk480_24 && func_02017ee8(arg0) == 4 && func_02012e50() == 0) {
        arg0->unk10_8 = 12;
        func_02017f08();
        work->unk494_0 = 1;
        if (!work->unk488_0) {
            func_02019680(3, 1);
        }
    }
}
