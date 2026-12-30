#include "game/main_shared.h"
extern Main_02019a88 *func_02019a88(void);
int func_020199fc(int a) {
    Main_02019a88 *state = func_02019a88();
    int flags = state->unk48c;

    if (flags & (1u << (a - 1))) {
        return 1;
    }
    return 0;
}
