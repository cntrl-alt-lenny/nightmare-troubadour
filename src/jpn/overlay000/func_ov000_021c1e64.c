#include "../game/ov000_shared.h"

extern int (*data_ov000_0226f340[])(void);

int func_ov000_021c1e64(void) {
    Ov000_0225dcc4 *state = &data_ov000_02272b04;

    if (data_ov000_0226f340[state->unk3c] != 0) {
        if (data_ov000_0226f340[state->unk3c]()) {
            state->unk3c++;
        }
        return 0;
    }
    state->unk3c = 0;
    return 1;
}
