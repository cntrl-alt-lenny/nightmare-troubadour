#include "../game/script_objects.h"
#include <nitro/mi.h>

extern ScriptLightSet data_0218f14c[1];

int func_0202193c(void) {
    MI_CpuClear32(&data_0218f14c, sizeof(data_0218f14c));
    return 1;
}
