#include "game/main_shared.h"
#include "game/ov000_shared.h"
#include "game/ov015_shared.h"

struct SoundEntry;

extern Ov015_0226ba90 data_ov015_0226ba90;
extern Ov000_02279324 data_ov015_0226bf10;
extern Main_02094c60 data_02094c60;

extern int func_02006590(void);
extern void func_ov000_021b6b8c(Ov000_02279324 *bar);
extern void func_ov000_021b6ba0(Ov000_02279324 *bar);
extern void func_ov000_021b6b54(Ov000_02279324 *bar);
extern void func_ov000_021b6b34(Ov000_02279324 *bar);

void func_ov015_0226717c(void) {
    Ov015_0226ba90 *work = &data_ov015_0226ba90;
    Ov000_02279324 *bar = &data_ov015_0226bf10;
    int row = work->unkBCA;

    if (work->unkBCC_9 != 1) {
        return;
    }
    if (Touch_IsHeld()) {
        return;
    }
    if (func_02006590()) {
        return;
    }
    if (data_02094c60.unk46 & 0x40) {
        if (row == 1) {
            func_ov000_021b6b8c(bar);
        }
        if (work->unkBC4_17 != 0) {
            work->unkBC4_17--;
        }
        work->unkBCC_17 = 0;
        Sound_PlayEffect(0x4c, -1, 0, 1);
    } else if (data_02094c60.unk46 & 0x80) {
        if (row == (work->unkBCC_0 < 6 ? work->unkBCC_0 : 6)) {
            func_ov000_021b6ba0(bar);
        }
        if (work->unkBC4_17 < work->unkBCC_0 - 1) {
            work->unkBC4_17++;
        }
        work->unkBCC_17 = 0;
        Sound_PlayEffect(0x4c, -1, 0, 1);
    } else if (data_02094c60.unk46 & 0x10) {
        work->unkBC4_17 += 6;
        if (work->unkBC4_17 > work->unkBCC_0 - 1) {
            work->unkBC4_17 = work->unkBCC_0 - 1;
        }
        func_ov000_021b6b54(bar);
        work->unkBCC_17 = 0;
        Sound_PlayEffect(0x4c, -1, 0, 1);
    } else if (data_02094c60.unk46 & 0x20) {
        if (work->unkBC4_17 < 6) {
            work->unkBC4_17 = 0;
        } else {
            work->unkBC4_17 -= 6;
        }
        func_ov000_021b6b34(bar);
        work->unkBCC_17 = 0;
        Sound_PlayEffect(0x4c, -1, 0, 1);
    }
}
