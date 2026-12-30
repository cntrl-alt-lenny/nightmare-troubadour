#include <runtime/string.h>
#include "../game/ov011_shared.h"

extern char data_ov011_02290998[];

void func_ov011_0227c520(u8 *param) {
    strcpy(data_ov011_02290998, (const char *)(param + 1));
    data_ov011_022908b8.unk100 = param[0];
}
