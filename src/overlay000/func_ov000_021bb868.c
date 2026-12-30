#include "game/ov000_shared.h"

extern Ov000_0225a858 data_ov000_0225a858;

void func_ov000_021bb868(int index) {
    Ov000_0225a858 *state = &data_ov000_0225a858;

    switch (index) {
    case 0:
        break;
    case 1: {
        Ov000_021bb7a0 *src = state->unk1090;
        Ov000_021bb7a0 *dst = state->unk1248;
        u32 j;
        u32 i;

        state->unk26C4 = 0;
        for (i = 0; i < state->unk26B8; i++, src++) {
            for (j = 0; j < src->unk0_19; j++) {
                Ov000_021bb7a0 *entry = &dst[state->unk26C4];

                entry->unk0 = src->unk0;
                entry->unk0_19 = 1;
                if (src->unk0_19 - src->unk0_27 - j == 0) {
                    entry->unk0_27 = 1;
                }
                entry->unk0_16 = index;
                state->unk26C4++;
            }
        }
        return;
    }
    case 2: {
        Ov000_021bb7a0 *src = state->unk1400;
        Ov000_021bb7a0 *dst = state->unk1478;
        u32 j;
        u32 i;

        state->unk26C8 = 0;
        for (i = 0; i < state->unk26BC; i++, src++) {
            for (j = 0; j < src->unk0_19; j++) {
                Ov000_021bb7a0 *entry = &dst[state->unk26C8];

                entry->unk0 = src->unk0;
                entry->unk0_19 = 1;
                entry->unk0_16 = index;
                if (src->unk0_19 - src->unk0_27 - j == 0) {
                    entry->unk0_27 = 1;
                }
                state->unk26C8++;
            }
        }
        return;
    }
    case 4: {
        Ov000_021bb7a0 *src = state->unk14F0;
        Ov000_021bb7a0 *dst = state->unk150C;
        u32 j;
        u32 i;

        state->unk26CC = 0;
        for (i = 0; i < state->unk26C0; i++, src++) {
            for (j = 0; j < src->unk0_19; j++) {
                Ov000_021bb7a0 *entry = &dst[state->unk26CC];

                entry->unk0 = src->unk0;
                entry->unk0_19 = 1;
                entry->unk0_16 = index;
                if (src->unk0_19 - src->unk0_27 - j == 0) {
                    entry->unk0_27 = 1;
                }
                state->unk26CC++;
            }
        }
        return;
    }
    }
}
