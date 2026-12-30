#include "../game/main_shared.h"
extern Main_02019a88 *func_020198c8(void);
int func_0201983c(int a) {
    Main_02019a88 *state = func_020198c8();
    int flags = state->unk48c;

    if (flags & (1u << (a - 1))) {
        return 1;
    }
    return 0;
}
