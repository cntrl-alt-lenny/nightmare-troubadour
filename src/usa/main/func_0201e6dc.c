#include "../game/script_objects.h"

int func_0201e6dc(Script *script, const u32 *list) {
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
            entry->object = func_0202072c(entry->commands);
            break;
        case 1:
            entry->object = func_020212c4(entry->commands);
            break;
        case 2:
            entry->object = func_020218c0(entry->commands);
            break;
        case 3:
            entry->object = func_02023b50(entry->commands);
            break;
        case 4:
            entry->object = func_02024a08(entry->commands);
            break;
        case 5:
            entry->object = func_02025aa8(entry->commands);
            break;
        case 6:
            entry->object = func_02026804(entry->commands);
            break;
        default:
            count--;
            entry--;
            break;
        }
    }
    return count;
}
