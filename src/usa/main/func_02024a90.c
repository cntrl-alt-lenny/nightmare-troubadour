#include "../game/script_objects.h"
#include <nitro/mi.h>

extern ScriptBackground data_0219a5f4[8];

int func_02024a90(void) {
    MI_CpuClear32(&data_0219a5f4, sizeof(data_0219a5f4));
    return 1;
}
