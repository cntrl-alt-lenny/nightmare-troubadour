#include "../game/main_shared.h"
extern Main_02019a88 *func_02019880(void);
extern void func_020187c0(int a);
extern int func_020198f0(void);
extern int func_02018fd0(int id);
extern int func_ov000_021c1e04(int row, int column);
extern int func_02018ad8(void);
extern int func_02019868(int id, int index);
extern int func_02013594(int row, int offset);
extern void func_02019000(int id);

void func_02013478(void) {
    Main_02019a88 *base = func_02019880();
    Main_020192dc *state = &base->unk3c0;
    int id;

    if (state->unkc & 0x3000) {
        id = state->unk10;
        func_020187c0(id);
    } else {
        id = func_020198f0();
    }

    if (func_02018fd0(id) != 0 && (state->unkc & 0x1000) == 0) {
        state->unk0 = func_ov000_021c1e04(id, 1);
        if (state->unk0 == 0 || func_02019868(id, func_02018ad8()) != 0) {
            state->unk0 = func_02013594(id, 0);
        }
        func_02019000(id);
        state->unk10 = id;
        func_020187c0(id);
        return;
    }

    if (state->unkc & 0x1000) {
        state->unk0 = func_ov000_021c1e04(id, 0x13);
        if (func_02018fd0(id) != 0) {
            func_02019000(id);
        }
    } else {
        state->unk0 = func_02013594(id, 0);
        state->unk10 = id;
    }

    if (state->unkc & 0x800) {
        state->unk4 = 1;
        base->unk4ac = 1;
        state->unk10 = id;
    }
}
