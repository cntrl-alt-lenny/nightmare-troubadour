#include "game/main_shared.h"

extern Main_02096fa8 data_02096fa8;
extern unsigned short data_020975cc[];

int func_ov000_021c3284(int *args) {
    data_020975cc[data_02096fa8.unk618++] = args[1];
    return 1;
}
