#include "game/main_shared.h"
#include "game/ov000_shared.h"

extern Main_02096fa8 data_02096fa8;
extern Ov000_0225dcc4 data_ov000_0225dcc4;

int func_ov000_021c6628(int arg0) {
    Ov000_0225dcc4 *state = &data_ov000_0225dcc4;
    int x;
    int i;

    if (data_02096fa8.language == 0) {
        return (arg0 + 5) * 12 - state->unk6c / 2 + 0x40;
    }
    x = 0x7c - state->unk6c / 2;
    for (i = 0; i < arg0; i++) {
        x += state->unk70[i];
    }
    return x;
}
