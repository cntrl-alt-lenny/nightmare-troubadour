#include "../game/shared_scene.h"

extern int func_02009e2c(void);

void func_02009ccc(void) {
    SharedState *state = &gSharedState;

    if (func_02009e2c() == 0) {
        state->choice = 0;
        state->result = 0;
        state->unkb50 = 0x16;
    }
}
