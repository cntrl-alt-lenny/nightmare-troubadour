#include "game/main_shared.h"
#include "game/ov000_shared.h"

extern Ov000State data_ov000_0225d1d4;
extern Main_020192dc *func_020192dc(void);
extern Main_02019a88 *func_02019a88(void);

int func_ov000_021c3788(int *args) {
    Ov000State *state = &data_ov000_0225d1d4;
    Main_020192dc *unk;

    state->unk30 = args[1];
    state->unk2c = args[2];
    if (state->unk30 == 1) {
        unk = func_020192dc();
        unk->unk4 = 1;
        unk->unk10 = state->unk2c;
        if (!unk->unk18_1) {
            func_02019a88()->unk4ac = 1;
        }
    }
    return 1;
}
