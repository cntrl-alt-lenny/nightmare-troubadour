typedef struct {
    char pad0[0x14];
    short unk14;
    short unk16;
} ScriptQueue;

typedef struct {
    char pad0[0x38];
    void *data;
} ScriptLoadRequest;

typedef struct {
    char pad0[0x1314];
    ScriptLoadRequest loads[0x80];
    short unk3114;
    short unk3116;
} ScriptShared;

extern ScriptQueue data_021908f4; /* lies inside gScriptShared, at 0x3100 */
extern ScriptShared gScriptShared;

extern void func_02006d70(void *arg0);

int func_0201f3b8(void) {
    ScriptShared *shared = &gScriptShared;
    ScriptLoadRequest *entry;
    short index = data_021908f4.unk16;

    if (index != data_021908f4.unk14) {
        do {
            entry = &shared->loads[index];
            if (entry->data != 0) {
                func_02006d70(entry->data);
                entry->data = 0;
            }
            shared->unk3114++;
            if (shared->unk3114 >= 0x80) {
                shared->unk3114 = 0;
            }
            index = shared->unk3116;
        } while (index != shared->unk3114);
    }
    return 1;
}
