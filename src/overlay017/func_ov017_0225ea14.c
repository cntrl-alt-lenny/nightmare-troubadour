#include "game/main_shared.h"
#include "game/ov000_shared.h"
#include "game/ov017_shared.h"

struct SoundEntry;

extern Ov017_02260770 data_ov017_02260770;
extern Ov000_02279324 data_ov017_0226097c;
extern Main_02094c60 data_02094c60;

extern int func_02006590(void);
extern void func_ov000_021b6b8c(Ov000_02279324 *bar);
extern void func_ov000_021b6ba0(Ov000_02279324 *bar);
extern void func_ov000_021b6b54(Ov000_02279324 *bar);
extern void func_ov000_021b6b34(Ov000_02279324 *bar);
extern int func_ov000_021b6bc8(void *bar);

void func_ov017_0225ea14(void) {
    Ov017_02260770 *state = &data_ov017_02260770;
    Ov000_02279324 *bar = &data_ov017_0226097c;
    int row = state->unk47b;

    if (state->unk47c_8 == 0) {
        return;
    }
    if (Touch_IsHeld()) {
        return;
    }
    if (func_02006590()) {
        return;
    }
    if (data_02094c60.unk46 & 0xf0) {
        if (data_02094c60.unk46 & 0x40) {
            if (state->unk474_1 != 0) {
                if (row == 1) {
                    func_ov000_021b6b8c(bar);
                }
                state->unk474_1--;
                state->unk480 = 0;
                Sound_PlayEffect(0x4c, -1, 0, 1);
            }
        } else if (data_02094c60.unk46 & 0x80) {
            if (state->unk474_1 < state->unk47c_8 - 1) {
                if (row == (state->unk47c_8 >= 6 ? 6 : state->unk47c_8)) {
                    func_ov000_021b6ba0(bar);
                }
                state->unk474_1++;
                state->unk480 = 0;
                Sound_PlayEffect(0x4c, -1, 0, 1);
            }
        } else if (data_02094c60.unk46 & 0x10) {
            state->unk474_1 += 6;
            if (state->unk474_1 > state->unk47c_8 - 1) {
                state->unk474_1 = state->unk47c_8 - 1;
            }
            func_ov000_021b6b54(bar);
            state->unk480 = 0;
            Sound_PlayEffect(0x4c, -1, 0, 1);
        } else if (data_02094c60.unk46 & 0x20) {
            if (state->unk474_1 < 6) {
                state->unk474_1 = 0;
            } else {
                state->unk474_1 -= 6;
            }
            func_ov000_021b6b34(bar);
            state->unk480 = 0;
            Sound_PlayEffect(0x4c, -1, 0, 1);
        }
        if (state->unk474_1 < func_ov000_021b6bc8(bar)) {
            state->unk474_1 = func_ov000_021b6bc8(bar);
        }
        if (state->unk474_1 >= func_ov000_021b6bc8(bar) + 6) {
            state->unk474_1 = func_ov000_021b6bc8(bar) + 5;
        }
    } else if (state->unk47c_16) {
        if (data_02094c60.unk44 & 0x300) {
            state->unk12C |= 4;
        }
    }
}
