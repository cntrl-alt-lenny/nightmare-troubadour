#include "game/script_objects.h"

int func_0201e884(Script *script, const u32 *list) {
    int count;
    ScriptEntry *entry;
    const u32 *commands;

    entry = script->entries;
    commands = list;
    commands++;
    for (count = 0; count < 0x80; count++, entry++) {
        u32 word = *commands;
        if ((word >> 24) == 0xf0) {
            break;
        }
        commands++;
        entry->commands = (const void *)word;
        entry->type = *commands++;
        switch (entry->type) {
        case 0:
            entry->object = func_020208d4(entry->commands);
            break;
        case 1:
            entry->object = func_0202146c(entry->commands);
            break;
        case 2:
            entry->object = func_02021a68(entry->commands);
            break;
        case 3:
            entry->object = func_02023cf8(entry->commands);
            break;
        case 4:
            entry->object = func_02024bb0(entry->commands);
            break;
        case 5:
            entry->object = func_02025c50(entry->commands);
            break;
        case 6:
            entry->object = func_020269ac(entry->commands);
            break;
        default:
            count--;
            entry--;
            break;
        }
    }
    return count;
}
