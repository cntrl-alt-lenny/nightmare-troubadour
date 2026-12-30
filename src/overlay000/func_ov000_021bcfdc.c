#include "game/ov000_shared.h"

extern Ov000_0225a858 data_ov000_0225a858;

extern Ov000_021bb7a0 *func_ov000_021bc934(int id);
extern int func_ov000_021bc994(int id);
extern int func_ov000_021bdeac(int arg0, int arg1, Ov000_021bb7a0 *src, Ov000_021bb7a0 *dst, int count);
extern void func_ov000_021bc8dc(int id, int count);

void func_ov000_021bcfdc(int id, int arg1, int arg2, int arg3) {
    Ov000_0225a858 *state = &data_ov000_0225a858;
    Ov000_021bb7a0 *entries = func_ov000_021bc934(id);
    int count = func_ov000_021bc994(id);

    if (arg3 == 0) {
        state->unk26D4 = func_ov000_021bc994(id);
        Copy32(entries, state->unk1528, func_ov000_021bc994(id) * sizeof(Ov000_021bb7a0));
        state->unk26D0 = id;
        state->unk26D8_0 = 1;
    }
    func_ov000_021bc8dc(id, func_ov000_021bdeac(arg1, arg2, entries, entries, count));
}
