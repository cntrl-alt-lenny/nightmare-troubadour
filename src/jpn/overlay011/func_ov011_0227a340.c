#include <runtime/string.h>
#include "../game/ov011_shared.h"

extern char data_ov011_0228e7b8[];

void func_ov011_0227a340(u8 *param) {
    strcpy(data_ov011_0228e7b8, (const char *)(param + 1));
    data_ov011_0228e6d8.unk100 = param[0];
}
