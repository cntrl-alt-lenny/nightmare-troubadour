#include "../game/main_shared.h"
extern Main_02019a88 *func_020198c8(void);
extern void func_02017948(Main_020192dc *arg0);
extern void func_02017410(Main_020192dc *arg0);
extern void func_02016f34(void *arg0);
extern void func_02016b14(Main_020192dc *arg0);
extern void func_02016960(Main_020192dc *arg0);
extern void func_0201636c(Main_020192dc *arg0);
extern void func_020158e4(Main_020192dc *arg0);
extern void func_020150d0(Main_020192dc *arg0);
extern void func_020149fc(Main_020192dc *arg0);
extern void func_020145b4(Main_020192dc *arg0);
extern void func_020141a4(Main_020192dc *arg0);

void func_02014048(Main_020192dc *arg0) {
    Main_02019a88 *work = func_020198c8();
    int prev = work->unk4ac;

    work->unk488_1 = 1;
    work->unk4ac = 10;
    while (work->unk488_1) {
        work->unk488_1 = 0;
        switch (work->unk4b0) {
        case 0:
            func_02017948(arg0);
            break;
        case 1:
            func_02017410(arg0);
            break;
        case 2:
            func_02016f34(arg0);
            break;
        case 3:
            func_02016b14(arg0);
            break;
        case 4:
            func_02016960(arg0);
            break;
        case 5:
            func_0201636c(arg0);
            break;
        case 6:
            func_020158e4(arg0);
            break;
        case 7:
            func_020150d0(arg0);
            break;
        case 8:
            func_020149fc(arg0);
            break;
        case 9:
            func_020145b4(arg0);
            break;
        case 10:
            func_020141a4(arg0);
            break;
        }
    }
    if (work->unk4ac == 0 && work->unk3c0.unk10_8 != 0) {
        work->unk494_23 = 1;
    }
    if (work->unk4ac == 10) {
        work->unk4ac = prev;
    }
}
