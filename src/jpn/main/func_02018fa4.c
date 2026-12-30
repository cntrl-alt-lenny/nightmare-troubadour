#include "../game/main_shared.h"
extern Main_02019a88 *func_02019880(void);
extern u8 data_0205fff4[][16];

int func_02018fa4(int a) {
    return data_0205fff4[a - 1][func_02019880()->unk4b0];
}
