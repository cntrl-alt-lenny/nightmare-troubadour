#include "../game/ov000_shared.h"
#include "../game/save.h"

int func_ov000_021c41d0(int arg0) {
    Ov000_0225dcc4 *state = &data_ov000_02272b04;
    int x;
    int i;

    if (gSave.language == 0) {
        return (arg0 + 5) * 12 - state->unk6c / 2 + 0x40;
    }
    x = 0x7c - state->unk6c / 2;
    for (i = 0; i < arg0; i++) {
        x += state->unk70[i];
    }
    return x;
}
