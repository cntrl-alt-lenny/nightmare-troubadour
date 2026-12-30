#include "../game/main_shared.h"
extern Main_02019a88 *func_020198c8(void);
extern u8 data_02060034[][16];

int func_02018fec(int a) {
    return data_02060034[a - 1][func_020198c8()->unk4b0];
}
