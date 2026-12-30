#include <nitro/mi.h>
#include "game/script_objects.h"

extern ScriptLightSet data_02190a0c[1];
extern int Script_ResetLights(ScriptLightSet *o);

ScriptLightSet *func_02021a68(const void *value) {
    ScriptLightSet *pool = data_02190a0c;
    int i;

    for (i = 0; i < 1; i++) {
        if (pool[i].state.commands == 0) {
            break;
        }
    }
    if (i == 1) {
        return 0;
    }
    MI_CpuClear32(&pool[i], sizeof(ScriptLightSet));
    pool[i].state.commands = value;
    Script_ResetLights(&pool[i]);
    return &pool[i];
}
