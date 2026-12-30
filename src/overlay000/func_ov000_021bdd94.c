#include "game/ov000_shared.h"

extern Ov000_0225a858 data_ov000_0225a858;

extern Ov000_021bb7a0 *func_ov000_021bb7a0(int index);
extern int func_ov000_021bb808(int id);
extern void func_ov000_021be684(int mode, void *entries, int count, int arg3);

void func_ov000_021bdd94(int mode, int index, int unused) {
    Ov000_0225a858 *state = &data_ov000_0225a858;
    void *entries = func_ov000_021bb7a0(index);
    int count = func_ov000_021bb808(index);

    func_ov000_021be684(mode, entries, count, 0);
    if (mode != 1) {
        func_ov000_021be684(1, entries, count, 1);
    }
    state->unk267C[index].unk0_0 = mode;
}
