#include "game/main_shared.h"
extern Main_02019a88 *func_02019a88(void);
extern void func_02017b08(Main_020192dc *arg0);
extern void func_020175d0(Main_020192dc *arg0);
extern void func_020170f4(void *arg0);
extern void func_02016cd4(Main_020192dc *arg0);
extern void func_02016b20(Main_020192dc *arg0);
extern void func_0201652c(Main_020192dc *arg0);
extern void func_02015aa4(Main_020192dc *arg0);
extern void func_02015290(Main_020192dc *arg0);
extern void func_02014bbc(Main_020192dc *arg0);
extern void func_02014774(Main_020192dc *arg0);
extern void func_02014364(Main_020192dc *arg0);

void func_02014208(Main_020192dc *arg0) {
    Main_02019a88 *work = func_02019a88();
    int prev = work->unk4ac;

    work->unk488_1 = 1;
    work->unk4ac = 10;
    while (work->unk488_1) {
        work->unk488_1 = 0;
        switch (work->unk4b0) {
        case 0:
            func_02017b08(arg0);
            break;
        case 1:
            func_020175d0(arg0);
            break;
        case 2:
            func_020170f4(arg0);
            break;
        case 3:
            func_02016cd4(arg0);
            break;
        case 4:
            func_02016b20(arg0);
            break;
        case 5:
            func_0201652c(arg0);
            break;
        case 6:
            func_02015aa4(arg0);
            break;
        case 7:
            func_02015290(arg0);
            break;
        case 8:
            func_02014bbc(arg0);
            break;
        case 9:
            func_02014774(arg0);
            break;
        case 10:
            func_02014364(arg0);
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
