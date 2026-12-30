#include "game/main_shared.h"

extern Main_02096fa8 gSave;
extern unsigned short data_020975cc[];

int func_ov000_021c3284(int *args) {
    data_020975cc[gSave.unk618++] = args[1];
    return 1;
}
