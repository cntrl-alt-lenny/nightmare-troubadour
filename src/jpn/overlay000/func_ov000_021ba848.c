#include "../game/ov000_shared.h"

extern int Card_IsFusion(int id);
extern int func_ov000_021babd0(void);
extern int func_ov000_021baa2c(int id);

int func_ov000_021ba848(int id) {
    Ov000_0225a858 *state = &data_ov000_0226f6d8;

    if (data_ov000_022716d8.unk6D8_0 && id == state->unk26D0) {
        if (id == 1) {
            u32 i;
            int total = 0;

            for (i = 0; i < state->unk26D4; i++) {
                if (!Card_IsFusion(state->unk1528[i].unk0)) {
                    total += state->unk1528[i].unk0_19;
                }
            }
            for (i = 0; i < state->unk2678; i++) {
                if (!Card_IsFusion(state->unk25B8[i])) {
                    total--;
                }
            }
            return total;
        } else if (id == 3) {
            u32 i;
            int total = 0;

            for (i = 0; i < state->unk26D4; i++) {
                if (Card_IsFusion(state->unk1528[i].unk0)) {
                    total += state->unk1528[i].unk0_19;
                }
            }
            for (i = 0; i < state->unk2678; i++) {
                if (Card_IsFusion(state->unk25B8[i])) {
                    total--;
                }
            }
            return total;
        } else {
            u32 i;
            int total = 0;

            for (i = 0; i < state->unk26D4; i++) {
                total += state->unk1528[i].unk0_19;
            }
            return total - state->unk2678;
        }
    }
    if (id == 1) {
        return func_ov000_021babd0();
    }
    return func_ov000_021baa2c(id);
}
