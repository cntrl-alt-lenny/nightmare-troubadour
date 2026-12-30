#include "../game/script_objects.h"
#include <nitro/mi.h>

extern ScriptBackground data_0219a4f4[8];

int func_02024a48(void) {
    MI_CpuClear32(&data_0219a4f4, sizeof(data_0219a4f4));
    return 1;
}
