#include "../game/main_shared.h"
extern Main_02019a88 *func_02019880(void);
extern void func_02017900(Main_020192dc *arg0);
extern void func_020173c8(Main_020192dc *arg0);
extern void func_02016eec(void *arg0);
extern void func_02016acc(Main_020192dc *arg0);
extern void func_02016918(Main_020192dc *arg0);
extern void func_02016324(Main_020192dc *arg0);
extern void func_0201589c(Main_020192dc *arg0);
extern void func_02015088(Main_020192dc *arg0);
extern void func_020149b4(Main_020192dc *arg0);
extern void func_0201456c(Main_020192dc *arg0);
extern void func_0201415c(Main_020192dc *arg0);

void func_02014000(Main_020192dc *arg0) {
    Main_02019a88 *work = func_02019880();
    int prev = work->unk4ac;

    work->unk488_1 = 1;
    work->unk4ac = 10;
    while (work->unk488_1) {
        work->unk488_1 = 0;
        switch (work->unk4b0) {
        case 0:
            func_02017900(arg0);
            break;
        case 1:
            func_020173c8(arg0);
            break;
        case 2:
            func_02016eec(arg0);
            break;
        case 3:
            func_02016acc(arg0);
            break;
        case 4:
            func_02016918(arg0);
            break;
        case 5:
            func_02016324(arg0);
            break;
        case 6:
            func_0201589c(arg0);
            break;
        case 7:
            func_02015088(arg0);
            break;
        case 8:
            func_020149b4(arg0);
            break;
        case 9:
            func_0201456c(arg0);
            break;
        case 10:
            func_0201415c(arg0);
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
