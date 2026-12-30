#include "game/shared_scene.h"

extern int func_02009fb4(void);

void func_02009e54(void) {
    SharedState *state = &gSharedState;

    if (func_02009fb4() == 0) {
        state->choice = 0;
        state->result = 0;
        state->unkb50 = 0x16;
    }
}
