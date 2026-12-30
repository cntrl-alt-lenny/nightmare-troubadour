#include "../game/ov000_shared.h"
#include <nitro/mi.h>

extern Ov000_021bb7a0 *func_ov000_021ba788(int id);
extern int func_ov000_021ba7e8(int id);
extern void func_ov000_021bbbc4(Ov000_021bb7a0 *items, int count);
extern void func_ov000_021ba730(int id, int count);
extern void func_ov000_021baefc(void);
extern void func_ov000_021bc71c(int index);

/* The callers pass a value that is never read here. */
void func_ov000_021bacb0(u32 value) {
    Ov000_0225a858 *state = &data_ov000_0226f6d8;
    int id = data_ov000_022716d8.unk6D0;
    u32 i;
    u32 j;
    int mode;
    Ov000_021bb7a0 *entries = func_ov000_021ba788(id);

    func_ov000_021ba7e8(id);
    Copy32(data_ov000_02270c00, entries, data_ov000_022716d8.unk6D4 * sizeof(Ov000_021bb7a0));
    i = 0;
    if (i < data_ov000_022716d8.unk678) {
        do {
            for (j = 0; j < state->unk26D4; j++) {
                if (entries[j].unk0 == state->unk25B8[i]) {
                    if (entries[j].unk0_19 > 1) {
                        entries[j].unk0_19--;
                    } else {
                        func_ov000_021bbbc4(&entries[j], state->unk26D4 - j - 1);
                        state->unk26D4--;
                    }
                    break;
                }
            }
            i++;
        } while (i < state->unk2678);
    }
    func_ov000_021ba730(id, state->unk26D4);
    state->unk26D8_0 = 0;
    state->unk26D4 = 0;
    state->unk26D0 = 0;
    func_ov000_021baefc();
    mode = func_ov000_021bc77c(id)->unk0_0;
    func_ov000_021bc71c(id);
    func_ov000_021bc77c(id)->unk0_0 = mode;
}
