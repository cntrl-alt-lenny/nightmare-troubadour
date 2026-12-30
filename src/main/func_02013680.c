#include "game/main_shared.h"
extern Main_02019a88 *func_02019a88(void);
extern void func_020189c8(int a);
extern int func_02019af8(void);
extern int func_020191d8(int id);
extern int func_ov000_021c402c(int row, int column);
extern int func_02018ce0(void);
extern int func_02019a70(int id, int index);
extern int func_0201379c(int row, int offset);
extern void func_02019208(int id);

void func_02013680(void) {
    Main_02019a88 *base = func_02019a88();
    Main_020192dc *state = &base->unk3c0;
    int id;

    if (state->unkc & 0x3000) {
        id = state->unk10;
        func_020189c8(id);
    } else {
        id = func_02019af8();
    }

    if (func_020191d8(id) != 0 && (state->unkc & 0x1000) == 0) {
        state->unk0 = func_ov000_021c402c(id, 1);
        if (state->unk0 == 0 || func_02019a70(id, func_02018ce0()) != 0) {
            state->unk0 = func_0201379c(id, 0);
        }
        func_02019208(id);
        state->unk10 = id;
        func_020189c8(id);
        return;
    }

    if (state->unkc & 0x1000) {
        state->unk0 = func_ov000_021c402c(id, 0x13);
        if (func_020191d8(id) != 0) {
            func_02019208(id);
        }
    } else {
        state->unk0 = func_0201379c(id, 0);
        state->unk10 = id;
    }

    if (state->unkc & 0x800) {
        state->unk4 = 1;
        base->unk4ac = 1;
        state->unk10 = id;
    }
}
