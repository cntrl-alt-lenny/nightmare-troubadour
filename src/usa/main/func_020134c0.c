#include "../game/main_shared.h"
extern Main_02019a88 *func_020198c8(void);
extern void func_02018808(int a);
extern int func_02019938(void);
extern int func_02019018(int id);
extern int func_ov000_021c1f00(int row, int column);
extern int func_02018b20(void);
extern int func_020198b0(int id, int index);
extern int func_020135dc(int row, int offset);
extern void func_02019048(int id);

void func_020134c0(void) {
    Main_02019a88 *base = func_020198c8();
    Main_020192dc *state = &base->unk3c0;
    int id;

    if (state->unkc & 0x3000) {
        id = state->unk10;
        func_02018808(id);
    } else {
        id = func_02019938();
    }

    if (func_02019018(id) != 0 && (state->unkc & 0x1000) == 0) {
        state->unk0 = func_ov000_021c1f00(id, 1);
        if (state->unk0 == 0 || func_020198b0(id, func_02018b20()) != 0) {
            state->unk0 = func_020135dc(id, 0);
        }
        func_02019048(id);
        state->unk10 = id;
        func_02018808(id);
        return;
    }

    if (state->unkc & 0x1000) {
        state->unk0 = func_ov000_021c1f00(id, 0x13);
        if (func_02019018(id) != 0) {
            func_02019048(id);
        }
    } else {
        state->unk0 = func_020135dc(id, 0);
        state->unk10 = id;
    }

    if (state->unkc & 0x800) {
        state->unk4 = 1;
        base->unk4ac = 1;
        state->unk10 = id;
    }
}
