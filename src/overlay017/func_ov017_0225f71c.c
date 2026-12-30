#include "game/ov000_core.h"
#include "game/ov017_shared.h"
#include "game/scene2d.h"
#include "game/ov000_shared.h"

struct SoundEntry;

extern Ov017_02260770 data_ov017_02260770;
extern Ov000_02279324 data_ov017_0226097c;

extern int func_ov017_0225ed18(void);
extern int func_ov000_021b6bc8(void *);
extern void func_ov017_0225fc2c(int flags);
extern void func_ov017_0225f9b0(int flags, int first, int selected, int keep);
extern int func_ov000_021b6458(Ov000Button *self);

void func_ov017_0225f71c(int force) {
    Ov017_02260770 *state = &data_ov017_02260770;
    int row = func_ov017_0225ed18();
    int first = func_ov000_021b6bc8(&data_ov017_0226097c);
    int scrolled = 0;
    int moved = 0;

    if (state->unk47a != first) {
        state->unk47a = first;
        scrolled = 1;
    }
    if (row != 0) {
        if (row <= (int)state->unk47c_8) {
            state->unk47b = row;
            state->unk474_1 = state->unk47b - 1 + first;
            state->unk478 = state->unk474_1;
        }
        state->unk480 = 0;
    }
    if (state->unk478 != state->unk474_1) {
        state->unk478 = state->unk474_1;
        moved = 1;
        state->unk47c_16 = 0;
    }
    if (state->unk474_1 < first ||
        state->unk474_1 > first + (state->unk47c_8 < 6 ? state->unk47c_8 : 6) - 1 ||
        state->unk47c_8 == 0) {
        state->unk47b = 0;
    } else {
        state->unk47b = state->unk474_1 - first + 1;
    }
    if (scrolled || force) {
        func_ov017_0225fc2c(0xc);
        if (state->unk47b != 0 || scrolled) {
            func_ov017_0225f9b0(0xc, first, state->unk474_1 + 1, 0);
        }
    } else if (func_ov000_021b6458(&state->unk12c)) {
        func_ov017_0225fc2c(2);
        if (state->unk47b != 0) {
            func_ov017_0225f9b0(2, first, state->unk474_1 + 1, 1);
        }
        state->unk12c.chosen = 0;
        Sound_PlayEffect(0x35, -1, 0, 1);
    }
    if ((state->unk474_1 != state->unk47c_0 && state->unk47b != 0 && row != 0) || force || moved) {
        state->unk47c_16 = 0;
        state->unk47c_0 = state->unk474_1;
        func_ov017_0225fc2c(3);
        if (state->unk47b != 0) {
            func_ov017_0225f9b0(3, first, state->unk474_1 + 1, 0);
        }
        Sound_PlayEffect(0x4c, -1, 0, 1);
    }
}
