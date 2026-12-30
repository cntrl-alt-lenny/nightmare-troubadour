#include "../game/script_objects.h"
#include <nitro/mi.h>

ScriptSprite *func_02025aa8(const void *commands) {
    ScriptSprite *table = data_0219ac74;
    int i;
    ScriptSprite *entry;
    ScriptSprite *cursor = table;
    i = 0;
    do {
        if (!cursor->state.commands) {
            break;
        }
        cursor++;
        i++;
    } while (i < 128);
    if (i == 128) {
        return 0;
    }
    entry = &table[i];
    MI_CpuClear32(entry, sizeof(*entry));
    entry->state.commands = commands;
    return entry;
}
