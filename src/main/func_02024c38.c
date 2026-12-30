#include "game/script_objects.h"
#include <nitro/mi.h>

extern ScriptBackground data_0219beb4[8];

int func_02024c38(void) {
    MI_CpuClear32(&data_0219beb4, sizeof(data_0219beb4));
    return 1;
}
