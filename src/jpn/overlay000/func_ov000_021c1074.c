#include "../game/save.h"

extern unsigned short data_02095cac[];

int func_ov000_021c1074(int *args) {
    data_02095cac[gSave.unk618++] = args[1];
    return 1;
}
