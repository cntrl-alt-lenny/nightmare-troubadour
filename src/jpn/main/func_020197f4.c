#include "../game/main_shared.h"
extern Main_02019a88 *func_02019880(void);
int func_020197f4(int a) {
    Main_02019a88 *state = func_02019880();
    int flags = state->unk48c;

    if (flags & (1u << (a - 1))) {
        return 1;
    }
    return 0;
}
