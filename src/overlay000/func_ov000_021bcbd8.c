#include "game/ov000_shared.h"

extern Ov000_0225a858 data_ov000_0225a858;

extern int Card_IsRitualMonster(int id);

int func_ov000_021bcbd8(int id) {
    Ov000_0225a858 *state = &data_ov000_0225a858;
    int total = 0;
    u32 i;

    switch (id) {
    case 0: {
        Ov000_021bb7a0 *entries = state->unk0;

        for (i = 0; i < state->unk26B4; i++) {
            total += entries[i].unk0_19;
        }
        return total;
    }
    case 1: {
        Ov000_021bb7a0 *entries = state->unk1090;

        for (i = 0; i < state->unk26B8; i++) {
            total += entries[i].unk0_19;
        }
        return total;
    }
    case 2: {
        Ov000_021bb7a0 *entries = state->unk1400;

        for (i = 0; i < state->unk26BC; i++) {
            total += entries[i].unk0_19;
        }
        return total;
    }
    case 3: {
        Ov000_021bb7a0 *entries = state->unk1090;

        for (i = 0; i < state->unk26B8; i++) {
            if (Card_IsRitualMonster(entries[i].unk0)) {
                total += entries[i].unk0_19;
            }
        }
        return total;
    }
    case 4: {
        Ov000_021bb7a0 *entries = state->unk14F0;

        for (i = 0; i < state->unk26C0; i++) {
            total += entries[i].unk0_19;
        }
        return total;
    }
    }
    return 0;
}
