#include "../game/script_objects.h"
#include <nitro/mi.h>

extern ScriptLightSet data_0218f04c[1];

int func_020218f4(void) {
    MI_CpuClear32(&data_0218f04c, sizeof(data_0218f04c));
    return 1;
}
