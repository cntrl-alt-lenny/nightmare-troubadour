#include "../game/main_shared.h"
extern Main_02019a88 *func_020198c8(void);
void func_02019680(int a, u32 b) {
    Main_02019a88 *state = func_020198c8();
    int count = 0;
    int i;

    if (b == state->unk3dc[a - 1].unk0_0) {
        return;
    }
    if (b != 0) {
        for (i = 0; i < 37; i++) {
            if (state->unk3dc[i].unk0_0) {
                count++;
            }
        }
    }
    state->unk3dc[a - 1].unk0_0 = b;
    state->unk3dc[a - 1].unk0_2 = count;
}
