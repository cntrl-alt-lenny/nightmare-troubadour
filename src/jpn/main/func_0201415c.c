#include "../game/main_shared.h"
extern Main_02019a88 *func_02019880(void);
extern unsigned int func_02018910(void);
extern int func_02012dec(void);
extern unsigned int func_02017ea0(Main_020192dc *arg0);
extern void func_02017ec0(void);
extern void func_02019638(int a, u32 b);
extern int func_020187a0(void);
extern u32 func_ov000_021be784(void);
extern void func_02017e78(int arg0, int arg1);
extern void func_02017e54(void);
extern void func_020187c0(int a);
extern unsigned int func_020187d8(void);
extern int func_ov000_021c164c(int index);

void func_0201415c(Main_020192dc *arg0) {
    Main_02019a88 *work = func_02019880();

    if (work->unk4b4 == 0 && work->unk480_24 && (int)func_02018910() >= 20 &&
        func_02012dec() == 0 && func_02017ea0(arg0) == 4) {
        arg0->unk10_8 = 1;
        func_02017ec0();
        func_02019638(12, 1);
        return;
    }

    if (work->unk4b4 == 1 && work->unk480_24) {
        if (work->unk4b8 == 0) {
            work->unk4b8 = 2;
        }
        if (work->unk4b8 == 2 && func_020187a0() == 0x3a) {
            arg0->unk10_8 = 2;
            return;
        }
        if (work->unk4b8 != 1) {
            return;
        }
        if (func_ov000_021be784() == 0) {
            func_02017e78(2, 0);
            func_02017e54();
            return;
        }
        func_02017e78(1, 2);
        func_020187c0(0);
        return;
    }

    if (work->unk4b4 < 2) {
        return;
    }
    if (!work->unk480_24) {
        return;
    }

    if (func_020187d8() != 0) {
        arg0->unk10_8 = 0x10;
        if (!work->unk488_0) {
            work->unk4b4 = 0;
        }
    }

    switch (func_ov000_021c164c(1)) {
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
                func_02017ec0();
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
                func_02017ec0();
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
                func_02017ec0();
            }
            break;
        }
        break;
    }

    work->unk4ac = 0;
}
