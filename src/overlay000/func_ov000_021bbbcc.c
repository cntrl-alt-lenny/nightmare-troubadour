#include "game/ov000_shared.h"

typedef struct {
    Ov000_021bb7a0 unk0[0x424];
    Ov000_021bb7a0 unk1090[0xdc];
    Ov000_021bb7a0 unk1400[0x3c];
    Ov000_021bb7a0 unk14F0[0x471];
    u32 unk26B4;
    u32 unk26B8;
    u32 unk26BC;
    u32 unk26C0;
    u8 pad26C4[0x14];
    u32 unk26D8_0 : 1;
    u32 unk26D8_1 : 1;
    u32 unk26D8_2 : 1;
} Unk_0225a858;

extern Unk_0225a858 data_ov000_0225a858;

extern void func_ov000_021bdd6c(Ov000_021bb7a0 *items, int count);
extern void func_ov000_021bd0bc(int arg0, int arg1);
extern int func_02027604(int id);

int func_ov000_021bbbcc(int id, int index) {
    Unk_0225a858 *state = &data_ov000_0225a858;

    switch (id) {
    case 0: {
        Ov000_021bb7a0 *entries = state->unk0;
        Ov000_021bb7a0 *entry = &entries[index];
        int card = entries[index].unk0;

        if (index < state->unk26B4) {
            if (entry->unk0_19 > 1) {
                entry->unk0_19--;
            } else {
                func_ov000_021bdd6c(entry, state->unk26B4 - index - 1);
                state->unk26B4--;
            }
            func_ov000_021bd0bc(id, card);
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
                if (func_02027604(card) == 0) {
                    state->unk26D8_1 = 0;
                }
                func_ov000_021bdd6c(entry, state->unk26B8 - index - 1);
                state->unk26B8--;
            }
            func_ov000_021bd0bc(id, card);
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
                if (func_02027604(card) == 0) {
                    state->unk26D8_1 = 0;
                }
                func_ov000_021bdd6c(entry, state->unk26BC - index - 1);
                state->unk26BC--;
            }
            func_ov000_021bd0bc(id, card);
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
                func_ov000_021bdd6c(entry, state->unk26C0 - index - 1);
                state->unk26C0--;
            }
            func_ov000_021bd0bc(id, card);
            return 0;
        }
        break;
    }
    }
    return 1;
}
