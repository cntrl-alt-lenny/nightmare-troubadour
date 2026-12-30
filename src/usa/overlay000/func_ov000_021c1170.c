#include "../game/save.h"

extern unsigned short data_02095d0c[];

int func_ov000_021c1170(int *args) {
    data_02095d0c[gSave.unk618++] = args[1];
    return 1;
}
