#include "game/main_shared.h"
extern Main_02019a88 *func_02019a88(void);
extern u8 data_02060d20[][16];

int func_020191ac(int a) {
    return data_02060d20[a - 1][func_02019a88()->unk4b0];
}
