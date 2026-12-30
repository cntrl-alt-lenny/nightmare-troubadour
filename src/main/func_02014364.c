#include "game/main_shared.h"
extern Main_02019a88 *func_02019a88(void);
extern unsigned int func_02018b18(void);
extern int func_02012ff4(void);
extern unsigned int func_020180a8(Main_020192dc *arg0);
extern void func_020180c8(void);
extern void func_02019840(int a, u32 b);
extern int func_020189a8(void);
extern u32 func_ov000_021c0988(void);
extern void func_02018080(int arg0, int arg1);
extern void func_0201805c(void);
extern void func_020189c8(int a);
extern unsigned int func_020189e0(void);
extern int func_ov000_021c385c(int index);

void func_02014364(Main_020192dc *arg0) {
    Main_02019a88 *work = func_02019a88();

    if (work->unk4b4 == 0 && work->unk480_24 && (int)func_02018b18() >= 20 &&
        func_02012ff4() == 0 && func_020180a8(arg0) == 4) {
        arg0->unk10_8 = 1;
        func_020180c8();
        func_02019840(12, 1);
        return;
    }

    if (work->unk4b4 == 1 && work->unk480_24) {
        if (work->unk4b8 == 0) {
            work->unk4b8 = 2;
        }
        if (work->unk4b8 == 2 && func_020189a8() == 0x3a) {
            arg0->unk10_8 = 2;
            return;
        }
        if (work->unk4b8 != 1) {
            return;
        }
        if (func_ov000_021c0988() == 0) {
            func_02018080(2, 0);
            func_0201805c();
            return;
        }
        func_02018080(1, 2);
        func_020189c8(0);
        return;
    }

    if (work->unk4b4 < 2) {
        return;
    }
    if (!work->unk480_24) {
        return;
    }

    if (func_020189e0() != 0) {
        arg0->unk10_8 = 0x10;
        if (!work->unk488_0) {
            work->unk4b4 = 0;
        }
    }

    switch (func_ov000_021c385c(1)) {
    case 1:
        switch (work->unk4b4 - 2) {
        case 0:
            arg0->unk10_8 = 3;
            break;
        case 1:
            arg0->unk10_8 = 4;
            break;
        case 2:
            arg0->unk10_8 = 5;
            break;
        case 3:
            arg0->unk10_8 = 15;
            if (!work->unk488_0) {
                work->unk4b4 = 0;
                func_020180c8();
            }
            break;
        }
        break;
    case 2:
        switch (work->unk4b4 - 2) {
        case 0:
            arg0->unk10_8 = 6;
            break;
        case 1:
            arg0->unk10_8 = 7;
            break;
        case 2:
            arg0->unk10_8 = 8;
            break;
        case 3:
            arg0->unk10_8 = 9;
            break;
        case 4:
            arg0->unk10_8 = 15;
            if (!work->unk488_0) {
                work->unk4b4 = 0;
                func_020180c8();
            }
            break;
        }
        break;
    case 3:
        switch (work->unk4b4 - 2) {
        case 0:
            arg0->unk10_8 = 10;
            break;
        case 1:
            arg0->unk10_8 = 11;
            break;
        case 2:
            arg0->unk10_8 = 12;
            break;
        case 3:
            arg0->unk10_8 = 13;
            break;
        case 4:
            arg0->unk10_8 = 14;
            break;
        case 5:
            arg0->unk10_8 = 15;
            if (!work->unk488_0) {
                work->unk4b4 = 0;
                func_020180c8();
            }
            break;
        }
        break;
    }

    work->unk4ac = 0;
}
