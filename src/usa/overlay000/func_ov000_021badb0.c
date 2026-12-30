#include "../game/ov000_shared.h"
#include <nitro/mi.h>

extern Ov000_021bb7a0 *func_ov000_021ba888(int id);
extern int func_ov000_021ba8e8(int id);
extern void func_ov000_021bbcc0(Ov000_021bb7a0 *items, int count);
extern void func_ov000_021ba830(int id, int count);
extern void func_ov000_021baffc(void);
extern void func_ov000_021bc818(int index);

/* The callers pass a value that is never read here. */
void func_ov000_021badb0(u32 value) {
    Ov000_0225a858 *state = &data_ov000_022718b8;
    int id = data_ov000_022738b8.unk6D0;
    u32 i;
    u32 j;
    int mode;
    Ov000_021bb7a0 *entries = func_ov000_021ba888(id);

    func_ov000_021ba8e8(id);
    Copy32(data_ov000_02272de0, entries, data_ov000_022738b8.unk6D4 * sizeof(Ov000_021bb7a0));
    i = 0;
    if (i < data_ov000_022738b8.unk678) {
        do {
            for (j = 0; j < state->unk26D4; j++) {
                if (entries[j].unk0 == state->unk25B8[i]) {
                    if (entries[j].unk0_19 > 1) {
                        entries[j].unk0_19--;
                    } else {
                        func_ov000_021bbcc0(&entries[j], state->unk26D4 - j - 1);
                        state->unk26D4--;
                    }
                    break;
                }
            }
            i++;
        } while (i < state->unk2678);
    }
    func_ov000_021ba830(id, state->unk26D4);
    state->unk26D8_0 = 0;
    state->unk26D4 = 0;
    state->unk26D0 = 0;
    func_ov000_021baffc();
    mode = func_ov000_021bc878(id)->unk0_0;
    func_ov000_021bc818(id);
    func_ov000_021bc878(id)->unk0_0 = mode;
}
