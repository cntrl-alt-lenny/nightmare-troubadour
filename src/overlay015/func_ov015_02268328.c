#include "game/ov015_shared.h"
#include "game/ov000_shared.h"

struct SoundEntry;

extern Ov015_0226ba90 data_ov015_0226ba90;
extern Ov000_02279324 data_ov015_0226bf10;

extern int func_ov015_022673dc(void);
extern int func_ov000_021b6bc8(void *);
extern void func_ov015_02268c5c(int arg0);
extern void func_ov015_022684dc(int arg0, int arg1, int arg2, int arg3);
extern void func_ov015_0226713c(void);

void func_ov015_02268328(int force) {
    Ov015_0226ba90 *work = &data_ov015_0226ba90;
    int row = func_ov015_022673dc();
    int top = func_ov000_021b6bc8(&data_ov015_0226bf10);
    int scrolled = 0;
    int moved = 0;

    if (work->unkBC9 != top) {
        work->unkBC9 = top;
        scrolled = 1;
    }
    if (row != 0) {
        work->unkBCA = row;
        work->unkBC4_17 = work->unkBCA - 1 + top;
        work->unkBCC_17 = 0;
    }
    if (work->unkBC8 != work->unkBC4_17) {
        work->unkBC8 = work->unkBC4_17;
        moved = 1;
        work->unkBCC_8 = 0;
    }
    if (work->unkBC4_17 < top || work->unkBC4_17 > top + (work->unkBCC_0 < 6 ? work->unkBCC_0 : 6) - 1) {
        work->unkBCA = 0;
    } else {
        work->unkBCA = work->unkBC4_17 - top + 1;
    }
    if (scrolled || force) {
        func_ov015_02268c5c(0xc);
        func_ov015_022684dc(0xc, top, work->unkBC4_17, 0);
        func_ov015_0226713c();
    }
    if ((row != work->unkBCB && work->unkBCA != 0 && row != 0) || force || moved) {
        work->unkBCC_8 = 0;
        work->unkBCB = row;
        func_ov015_02268c5c(3);
        func_ov015_022684dc(3, top, work->unkBC4_17, 0);
        func_ov015_0226713c();
        Sound_PlayEffect(0x4c, -1, 0, 1);
    }
}
