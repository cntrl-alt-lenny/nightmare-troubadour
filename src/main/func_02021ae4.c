#include "game/script_objects.h"
#include <nitro/mi.h>

extern ScriptLightSet data_02190a0c[1];

int func_02021ae4(void) {
    MI_CpuClear32(&data_02190a0c, sizeof(data_02190a0c));
    return 1;
}
