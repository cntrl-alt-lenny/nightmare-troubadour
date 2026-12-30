#include "game/ov000_shared.h"

extern Ov000_0225c858 data_ov000_0225c858;
extern Ov000_0225a858 data_ov000_0225a858;
extern Ov000_021bb7a0 data_ov000_0225bd80[];

extern Ov000_021bb7a0 *func_ov000_021bc934(int id);
extern int func_ov000_021bc994(int id);
extern void func_ov000_021bdd6c(Ov000_021bb7a0 *items, int count);
extern void func_ov000_021bc8dc(int id, int count);
extern void func_ov000_021bd0a8(void);
extern Ov000_021be924 *func_ov000_021be924(int index);
extern void func_ov000_021be8c4(int index);

/* The callers pass a value that is never read here. */
void func_ov000_021bce5c(u32 value) {
    Ov000_0225a858 *state = &data_ov000_0225a858;
    int id = data_ov000_0225c858.unk6D0;
    u32 i;
    u32 j;
    int mode;
    Ov000_021bb7a0 *entries = func_ov000_021bc934(id);

    func_ov000_021bc994(id);
    Copy32(data_ov000_0225bd80, entries, data_ov000_0225c858.unk6D4 * sizeof(Ov000_021bb7a0));
    i = 0;
    if (i < data_ov000_0225c858.unk678) {
        do {
            for (j = 0; j < state->unk26D4; j++) {
                if (entries[j].unk0 == state->unk25B8[i]) {
                    if (entries[j].unk0_19 > 1) {
                        entries[j].unk0_19--;
                    } else {
                        func_ov000_021bdd6c(&entries[j], state->unk26D4 - j - 1);
                        state->unk26D4--;
                    }
                    break;
                }
            }
            i++;
        } while (i < state->unk2678);
    }
    func_ov000_021bc8dc(id, state->unk26D4);
    state->unk26D8_0 = 0;
    state->unk26D4 = 0;
    state->unk26D0 = 0;
    func_ov000_021bd0a8();
    mode = func_ov000_021be924(id)->unk0_0;
    func_ov000_021be8c4(id);
    func_ov000_021be924(id)->unk0_0 = mode;
}
