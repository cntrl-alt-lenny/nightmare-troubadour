#include "../game/ov000_shared.h"

extern Ov000_021bb7a0 *func_ov000_021ba888(int index);
extern int func_ov000_021ba8e8(int id);
extern void func_ov000_021bc5d8(int mode, void *entries, int count, int arg3);

void func_ov000_021bbd74(int mode, int index, int unused) {
    Ov000_0225a858 *state = &data_ov000_022718b8;
    void *entries = func_ov000_021ba888(index);
    int count = func_ov000_021ba8e8(index);

    func_ov000_021bc5d8(mode, entries, count, 0);
    if (mode != 1) {
        func_ov000_021bc5d8(1, entries, count, 1);
    }
    state->unk267C[index].unk0_0 = mode;
}
