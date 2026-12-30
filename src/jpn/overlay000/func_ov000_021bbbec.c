#include "../game/ov000_shared.h"

extern Ov000_021bb7a0 *func_ov000_021b95f4(int index);
extern int func_ov000_021b965c(int id);
extern void func_ov000_021bc4dc(int mode, void *entries, int count, int arg3);

void func_ov000_021bbbec(int mode, int index, int unused) {
    Ov000_0225a858 *state = &data_ov000_0226f6d8;
    void *entries = func_ov000_021b95f4(index);
    int count = func_ov000_021b965c(index);

    func_ov000_021bc4dc(mode, entries, count, 0);
    if (mode != 1) {
        func_ov000_021bc4dc(1, entries, count, 1);
    }
    state->unk267C[index].unk0_0 = mode;
}
