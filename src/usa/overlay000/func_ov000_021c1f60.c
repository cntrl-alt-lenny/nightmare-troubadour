#include "../game/ov000_shared.h"

extern int (*data_ov000_02271520[])(void);

int func_ov000_021c1f60(void) {
    Ov000_0225dcc4 *state = &data_ov000_02274ce4;

    if (data_ov000_02271520[state->unk3c] != 0) {
        if (data_ov000_02271520[state->unk3c]()) {
            state->unk3c++;
        }
        return 0;
    }
    state->unk3c = 0;
    return 1;
}
