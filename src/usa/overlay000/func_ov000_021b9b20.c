#include "../game/ov000_shared.h"

extern void func_ov000_021bbcc0(Ov000_021bb7a0 *items, int count);
extern void func_ov000_021bb010(int arg0, int arg1);
extern int func_0202745c(int id);

int func_ov000_021b9b20(int id, int index) {
    Ov000_0225a858 *state = &data_ov000_022718b8;

    switch (id) {
    case 0: {
        Ov000_021bb7a0 *entries = state->unk0;
        Ov000_021bb7a0 *entry = &entries[index];
        int card = entries[index].unk0;

        if (index < state->unk26B4) {
            if (entry->unk0_19 > 1) {
                entry->unk0_19--;
            } else {
                func_ov000_021bbcc0(entry, state->unk26B4 - index - 1);
                state->unk26B4--;
            }
            func_ov000_021bb010(id, card);
            return 0;
        }
        break;
    }
    case 1: {
        Ov000_021bb7a0 *entries = state->unk1090;
        Ov000_021bb7a0 *entry = &entries[index];
        int card = entries[index].unk0;

        if (index < state->unk26B8) {
            if (entry->unk0_19 > 1) {
                entry->unk0_19--;
            } else {
                if (func_0202745c(card) == 0) {
                    state->unk26D8_1 = 0;
                }
                func_ov000_021bbcc0(entry, state->unk26B8 - index - 1);
                state->unk26B8--;
            }
            func_ov000_021bb010(id, card);
            return 0;
        }
        break;
    }
    case 2: {
        Ov000_021bb7a0 *entries = state->unk1400;
        Ov000_021bb7a0 *entry = &entries[index];
        int card = entries[index].unk0;

        if (index < state->unk26BC) {
            if (entry->unk0_19 > 1) {
                entry->unk0_19--;
            } else {
                if (func_0202745c(card) == 0) {
                    state->unk26D8_1 = 0;
                }
                func_ov000_021bbcc0(entry, state->unk26BC - index - 1);
                state->unk26BC--;
            }
            func_ov000_021bb010(id, card);
            return 0;
        }
        break;
    }
    case 4: {
        Ov000_021bb7a0 *entries = state->unk14F0;
        Ov000_021bb7a0 *entry = &entries[index];
        int card = entries[index].unk0;

        if (index < state->unk26C0) {
            if (entry->unk0_19 > 1) {
                entry->unk0_19--;
            } else {
                func_ov000_021bbcc0(entry, state->unk26C0 - index - 1);
                state->unk26C0--;
            }
            func_ov000_021bb010(id, card);
            return 0;
        }
        break;
    }
    }
    return 1;
}
