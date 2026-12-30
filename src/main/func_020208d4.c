#include "game/memory_clear.h"

typedef struct {
    const void *commands;
    int timer;
    char pad8[0x60];
} ScriptObjectState;

typedef struct {
    char pad0[0x1044];
    ScriptObjectState objects[2];
} ScriptShared;

extern ScriptShared gScriptShared;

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
