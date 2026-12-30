#include "../game/script_objects.h"
#include <nitro/mi.h>

extern ScriptBackground data_0219a4f4[8];

ScriptBackground *func_020249c0(const void *value) {
    ScriptBackground *pool = data_0219a4f4;
    ScriptBackground *slot;
    int i;

    for (i = 0; i < 8; i++) {
        if (pool[i].state.commands == 0) {
            break;
        }
    }
    if (i == 8) {
        return 0;
    }
    slot = &pool[i];
    MI_CpuClear32(slot, sizeof(ScriptBackground));
    pool[i].state.commands = value;
    return slot;
}
