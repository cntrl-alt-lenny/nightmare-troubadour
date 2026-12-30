#include <nitro/mi.h>
#include "../game/ov000_shared.h"

extern Ov000_021bb7a0 *func_ov000_021ba888(int id);
extern int func_ov000_021ba8e8(int id);
extern void func_ov000_021ba830(int id, int count);

void func_ov000_021baf30(int id, int arg1, int arg2, int arg3) {
    Ov000_0225a858 *state = &data_ov000_022718b8;
    void *entries = func_ov000_021ba888(id);
    int count = func_ov000_021ba8e8(id);

    if (arg3 == 0) {
        state->unk26D4 = func_ov000_021ba8e8(id);
        Copy32(entries, state->unk1528, func_ov000_021ba8e8(id) * sizeof(Ov000_021bb7a0));
        state->unk26D0 = id;
        state->unk26D8_0 = 1;
    }
    func_ov000_021ba830(id, func_ov000_021bbe00(arg1, arg2, entries, entries, count));
}
