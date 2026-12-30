#include "game/ov000_shared.h"

extern Ov000_021bb7a0 *func_ov000_021bc80c(int id, int card);
extern int func_02007610(void);
extern int func_02027604(int id);
extern int Card_GetFrame(int id);
extern int func_ov000_021bcbd8(int id);
extern int func_ov000_021bcd7c(void);
extern int func_ov000_021bcdf0(int id, int index);
extern int func_ov000_021bd9e0(int first, int second);
extern u32 func_ov000_021bc8bc(int id, int index);

int func_ov000_021bc25c(int id, int card) {
    Ov000_0225a858 *state = &data_ov000_0225a858;
    Ov000_021bb7a0 *entry = func_ov000_021bc80c(id, card);
    int flag = func_02007610();
    int max;

    switch (id) {
    case 0:
        if (entry == 0) {
            u32 index = state->unk26B4;

            state->unk0[index].unk0 = card;
            state->unk0[index].unk0_19 = 1;
            state->unk0[index].unk0_16 = id;
            state->unk26B4++;
        } else {
            entry->unk0_19++;
        }
        break;
    case 1: {
        u32 index = state->unk26B8;
        int limit = func_02027604(card);
        int left = limit;
        u32 i;

        if (Card_GetFrame(card) == 2) {
            if (func_ov000_021bcbd8(3) >= 15) {
                return 1;
            }
        } else {
            max = (state->unk26B0 >= 1) * 15 + 80;
            if (func_ov000_021bcd7c() >= max) {
                return 1;
            }
        }
        for (i = 0; i < state->unk26B8; i++) {
            if (func_ov000_021bd9e0(card, func_ov000_021bcdf0(1, i))) {
                left -= func_ov000_021bc8bc(1, i);
            }
        }
        for (i = 0; i < state->unk26BC; i++) {
            if (func_ov000_021bd9e0(card, func_ov000_021bcdf0(2, i))) {
                left -= func_ov000_021bc8bc(2, i);
            }
        }
        if (entry == 0) {
            if (flag != 0 && limit == 0 && state->unk26D8_1 == 0) {
                state->unk26D8_1 = 1;
                left = 1;
            }
            if (left <= 0) {
                return 1;
            }
            state->unk1090[index].unk0 = card;
            state->unk1090[index].unk0_19 = 1;
            state->unk1090[index].unk0_16 = id;
            state->unk26B8++;
        } else {
            if (left <= 0) {
                return 1;
            }
            entry->unk0_19++;
        }
        break;
    }
    case 2: {
        u32 index = state->unk26BC;
        int limit = func_02027604(card);
        int left = limit;
        u32 i;

        max = state->unk26B0 == 1 ? 30 : 15;
        if (func_ov000_021bcbd8(2) >= max) {
            return 1;
        }
        if (Card_GetFrame(card) == 2) {
            return 1;
        }
        for (i = 0; i < state->unk26B8; i++) {
            if (func_ov000_021bd9e0(card, func_ov000_021bcdf0(1, i))) {
                left -= func_ov000_021bc8bc(1, i);
            }
        }
        for (i = 0; i < state->unk26BC; i++) {
            if (func_ov000_021bd9e0(card, func_ov000_021bcdf0(2, i))) {
                left -= func_ov000_021bc8bc(2, i);
            }
        }
        if (entry == 0) {
            if (flag != 0 && limit == 0 && state->unk26D8_1 == 0) {
                state->unk26D8_1 = 1;
                left = 1;
            }
            if (left <= 0) {
                return 1;
            }
            state->unk1400[index].unk0 = card;
            state->unk1400[index].unk0_19 = 1;
            state->unk1400[index].unk0_16 = id;
            state->unk26BC++;
        } else {
            if (left <= 0) {
                return 1;
            }
            entry->unk0_19++;
        }
        break;
    }
    case 4:
        if (func_ov000_021bcbd8(4) >= 7) {
            return 1;
        }
        if (entry == 0) {
            u32 index = state->unk26C0;

            state->unk14F0[index].unk0 = card;
            state->unk14F0[index].unk0_19 = 1;
            state->unk14F0[index].unk0_16 = id;
            state->unk26C0++;
        } else {
            entry->unk0_19++;
        }
        break;
    }
    return 0;
}
