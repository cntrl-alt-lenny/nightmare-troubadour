#include "../game/main_shared.h"
extern Main_02019a88 *func_02019880(void);
extern void func_02019638(int a, unsigned int b);
extern int func_020187a0(void);
extern unsigned int func_020187d8(void);
extern unsigned int func_02017ea0(Main_020192dc *arg0);
extern void func_02017ec0(void);

void func_02016918(Main_020192dc *arg0) {
    Main_02019a88 *work = func_02019880();

    if (work->unk4b4 == 0 && work->unk480_24) {
        arg0->unk10_8 = 1;
        work->unk494_3 = 1;
        func_02019638(4, 1);
        return;
    }
    if (work->unk4b4 == 1 && work->unk480_24) {
        if (work->unk4b8 == 0) {
            work->unk4b8 = 2;
        }
        if (work->unk4b8 == 2 && func_020187a0() == 12) {
            work->unk4ac = 0;
            arg0->unk10_8 = 2;
            work->unk494_14 = 1;
            return;
        }
        if (work->unk4b8 != 1) {
            return;
        }
        if (func_020187d8() == 0) {
            arg0->unk10_8 = 3;
            return;
        }
        arg0->unk10_8 = 4;
        return;
    }
    if (work->unk4b4 != 2) {
        return;
    }
    if (!work->unk480_24) {
        return;
    }
    if (func_02017ea0(arg0) != 4) {
        return;
    }
    arg0->unk10_8 = 5;
    func_02017ec0();
    func_02019638(5, 1);
}
