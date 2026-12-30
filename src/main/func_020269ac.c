#include "game/script_objects.h"
#include <nitro/mi.h>

typedef unsigned char u8;

typedef unsigned int u32;

extern u32 data_021aab34[0x1d8];
extern int func_0202613c(ScriptEffect *o);

ScriptEffect *func_020269ac(const void *value) {
    ScriptEffect *pool = (ScriptEffect *)data_021aab34;
    ScriptEffect *slot;
    int i;

    for (i = 0; i < 8; i++) {
        if (pool[i].state.commands == 0) {
            break;
        }
    }
    if (i == 8) {
        return 0;
    }
    MI_CpuClear32(&pool[i], sizeof(*slot));
    slot = &pool[i];
    slot->state.commands = value;
    func_0202613c(slot);
    return slot;
}
