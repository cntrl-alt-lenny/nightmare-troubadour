#include "../game/ov000_shared.h"

/* returns the result of its tail call, which is tested below */
extern int func_02007534(void);
extern Ov000_021bb7a0 *func_ov000_021ba760(int id, int card);
extern int func_0202745c(int id);

void func_ov000_021b9fb8(int id, int card, int count) {
    Ov000_0225a858 *state = &data_ov000_022718b8;
    int flag = func_02007534();
    Ov000_021bb7a0 *entry;

    if (count == 0) {
        return;
    }
    entry = func_ov000_021ba760(id, card);
    if (entry != 0) {
        entry->unk0_19++;
        return;
    }
    switch (id) {
    case 0:
        state->unk0[state->unk26B4].unk0 = card;
        state->unk0[state->unk26B4].unk0_19 = count;
        state->unk0[state->unk26B4].unk0_16 = id;
        state->unk26B4++;
        return;
    case 1:
        if (flag != 0 && func_0202745c(card) == 0) {
            state->unk26D8_1 = 1;
        }
        state->unk1090[state->unk26B8].unk0 = card;
        state->unk1090[state->unk26B8].unk0_19 = count;
        state->unk1090[state->unk26B8].unk0_16 = id;
        state->unk26B8++;
        return;
    case 2:
        if (flag != 0 && func_0202745c(card) == 0) {
            state->unk26D8_1 = 1;
        }
        state->unk1400[state->unk26BC].unk0 = card;
        state->unk1400[state->unk26BC].unk0_19 = count;
        state->unk1400[state->unk26BC].unk0_16 = id;
        state->unk26BC++;
        return;
    }
}
