#include "game/memory_clear.h"
#include "game/script_state.h"

ScriptObjectState *func_020208d4(const void *script) {
    ScriptShared *base = &gScriptShared;
    ScriptObjectState *entries;
    ScriptObjectState *entry;
    int i;

    for (i = 0; i < 2; i++) {
        if (!base->objects[i].commands) {
            break;
        }
    }
    if (i == 2) {
        return 0;
    }
    {
        entries = base->objects;
        entry = &entries[i];
        MI_CpuClear32(entry, sizeof(*entry));
    }
    entries[i].commands = script;
    entry->timer = 0;
    return entry;
}
