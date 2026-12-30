typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    int type;
    void *object;
    union {
        u32 value;
        void *commands;
    } unk8;
} ScriptEntry;

typedef struct {
    u8 pad0[0x18];
    ScriptEntry entries[0x80];
} Script;

extern void *func_020208d4(void *commands);
extern void *func_0202146c(void *commands);
extern void *func_02021a68(void *commands);
extern void *func_02023cf8(void *commands);
extern void *func_02024bb0(void *commands);
extern void *func_02025c50(void *commands);
extern void *func_020269ac(void *commands);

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
        entry->unk8.value = word;
        entry->type = *commands++;
        switch (entry->type) {
        case 0:
            entry->object = func_020208d4(entry->unk8.commands);
            break;
        case 1:
            entry->object = func_0202146c(entry->unk8.commands);
            break;
        case 2:
            entry->object = func_02021a68(entry->unk8.commands);
            break;
        case 3:
            entry->object = func_02023cf8(entry->unk8.commands);
            break;
        case 4:
            entry->object = func_02024bb0(entry->unk8.commands);
            break;
        case 5:
            entry->object = func_02025c50(entry->unk8.commands);
            break;
        case 6:
            entry->object = func_020269ac(entry->unk8.commands);
            break;
        default:
            count--;
            entry--;
            break;
        }
    }
    return count;
}
