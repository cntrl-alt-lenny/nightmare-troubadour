#include "game/ov000_shared.h"

extern Ov000_0225c858 data_ov000_0225c858;
extern Ov000_0225a858 data_ov000_0225a858;

extern u32 Card_GetId(int index);
extern int func_020275d8(int id);

void func_ov000_021bd858(void) {
    int i;
    Ov000_0225a858 *state = &data_ov000_0225a858;
    int id;
    int count;

    data_ov000_0225c858.unk6B4 = 0;
    for (i = 1; i < 0x434; i++) {
        id = Card_GetId(i);
        count = func_020275d8(id);
        if (count > 0) {
            state->unk0[state->unk26B4].unk0 = id;
            state->unk0[state->unk26B4].unk0_19 = count;
            state->unk0[state->unk26B4].unk0_16 = 0;
            state->unk26B4++;
        }
    }
    if (func_020275d8(0x1386) || func_020275d8(0x1387) || func_020275d8(0x1388)) {
        state->unk26D8_2 = 1;
    }
}
