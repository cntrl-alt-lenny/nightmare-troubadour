#include "../game/ov000_shared.h"

typedef struct {
    u32 unk0 : 16;
    u32 unk0_16 : 3;
    u32 unk0_19 : 8;
    u32 unk0_27 : 5;
} Entry;

extern Entry data_ov000_02272948[110];

extern int Card_IsFusion(int id);

int func_ov000_021bacd0(void) {
    Ov000_0225a858 *state = &data_ov000_022718b8;
    u32 i;
    int total = 0;
    Entry *entries = data_ov000_02272948;

    i = 0;
    if (i < data_ov000_022738b8.unk6B8) {
        do {
            if (!Card_IsFusion(entries[i].unk0)) {
                total += entries[i].unk0_19;
            }
            i++;
        } while (i < state->unk26B8);
    }
    return total;
}
