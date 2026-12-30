#include "../game/main_shared.h"
extern Main_02019a88 *func_02019880(void);
extern unsigned int func_02017ea0(Main_020192dc *arg0);
extern void func_02019638(int a, u32 b);
extern void func_02017e78(int arg0, int arg1);
extern void func_02017e54(void);
extern int func_020187fc(int id, int result);
extern unsigned int func_02018910(void);
extern void func_02018a0c(int arg0);
extern int func_020187a0(void);
extern int func_02012e08(void);
extern void func_02017ec0(void);

void func_02017900(Main_020192dc *arg0) {
    Main_02019a88 *work = func_02019880();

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
        if (work->unk4b8 == 2 && func_02017ea0(arg0) == 4) {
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
        if (work->unk4b8 == 8 && func_02017ea0(arg0) == 9) {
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
        if (work->unk4b8 == 1 && func_02017ea0(arg0) == 3) {
            arg0->unk10_8 = 0x75;
            work->unk490 |= 1;
        }
        return;
    }
    if (work->unk4b4 == 4 && work->unk480_24) {
        if (work->unk4b8 == 0) {
            work->unk4b8 = 4;
        }
        if (work->unk4b8 == 4 && func_02017ea0(arg0) == 9) {
            arg0->unk10_8 = 0x69;
            func_02019638(1, 1);
            func_02019638(2, 1);
            return;
        }
        if (work->unk4b8 == 3) {
            arg0->unk10_8 = 10;
            return;
        }
        if (work->unk4b8 == 2) {
            work->unk490 &= ~1;
            func_02017e78(4, 1);
            func_02017e54();
            return;
        }
        if (work->unk4b8 == 1 && func_020187fc(2, 0) >= 1 && func_020187fc(4, 0) >= 1 &&
            func_020187fc(0x13, 0) >= 1 && func_020187fc(0x19, 0) >= 1 &&
            func_020187fc(0x28, 0) >= 1 && (int)func_02018910() >= 4) {
            func_02018a0c(1);
        }
        return;
    }
    if (work->unk4b4 == 5 && work->unk480_24 && func_020187a0() == 1) {
        arg0->unk10_8 = 11;
        work->unk490 &= ~1;
        return;
    }
    if (work->unk4b4 == 6 && work->unk480_24 && func_02017ea0(arg0) == 4 && func_02012e08() == 0) {
        arg0->unk10_8 = 12;
        func_02017ec0();
        work->unk494_0 = 1;
        if (!work->unk488_0) {
            func_02019638(3, 1);
        }
    }
}
