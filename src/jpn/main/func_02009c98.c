#include "../game/shared_scene.h"

extern int func_02009df8(void);

void func_02009c98(void) {
    SharedState *state = &gSharedState;

    if (func_02009df8() == 0) {
        state->choice = 0;
        state->result = 0;
        state->unkb50 = 0x16;
    }
}
