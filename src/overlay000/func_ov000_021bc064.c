#include "game/ov000_shared.h"

extern Ov000_0225a858 data_ov000_0225a858;

/* returns the result of its tail call, which is tested below */
extern int func_02007610(void);
extern Ov000_021bb7a0 *func_ov000_021bc80c(int id, int card);
extern int func_02027604(int id);

void func_ov000_021bc064(int id, int card, int count) {
    Ov000_0225a858 *state = &data_ov000_0225a858;
    int flag = func_02007610();
    Ov000_021bb7a0 *entry;

    if (count == 0) {
        return;
    }
    entry = func_ov000_021bc80c(id, card);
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
        if (flag != 0 && func_02027604(card) == 0) {
            state->unk26D8_1 = 1;
        }
        state->unk1090[state->unk26B8].unk0 = card;
        state->unk1090[state->unk26B8].unk0_19 = count;
        state->unk1090[state->unk26B8].unk0_16 = id;
        state->unk26B8++;
        return;
    case 2:
        if (flag != 0 && func_02027604(card) == 0) {
            state->unk26D8_1 = 1;
        }
        state->unk1400[state->unk26BC].unk0 = card;
        state->unk1400[state->unk26BC].unk0_19 = count;
        state->unk1400[state->unk26BC].unk0_16 = id;
        state->unk26BC++;
        return;
    }
}
