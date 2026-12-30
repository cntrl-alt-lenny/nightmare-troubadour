#include "../game/main_shared.h"
extern Main_02019a88 *func_02019880(void);
void func_02019638(int a, u32 b) {
    Main_02019a88 *state = func_02019880();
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
