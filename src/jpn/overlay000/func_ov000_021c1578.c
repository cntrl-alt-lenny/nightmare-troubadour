#include "../game/main_shared.h"
#include "../game/ov000_shared.h"

extern Main_020192dc *func_020190d4(void);
extern Main_02019a88 *func_02019880(void);

int func_ov000_021c1578(int *args) {
    Ov000State *state = &data_ov000_02272024;
    Main_020192dc *unk;

    state->unk30 = args[1];
    state->unk2c = args[2];
    if (state->unk30 == 1) {
        unk = func_020190d4();
        unk->unk4 = 1;
        unk->unk10 = state->unk2c;
        if (!unk->unk18_1) {
            func_02019880()->unk4ac = 1;
        }
    }
    return 1;
}
