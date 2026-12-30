typedef struct {
    char pad0[0x14];
    short unk14;
    short unk16;
} ScriptQueue;

typedef struct {
    char pad0[0x3114];
    short unk3114;
    short unk3116;
} ScriptShared;

extern ScriptQueue data_021908f4; /* lies inside gScriptShared, at 0x3100 */
extern ScriptShared gScriptShared;

int func_0201f454(void) {
    ScriptShared *shared = &gScriptShared;

    if (data_021908f4.unk14 > data_021908f4.unk16) {
        return shared->unk3114 - shared->unk3116;
    }
    if (shared->unk3114 < shared->unk3116) {
        return shared->unk3114 - shared->unk3116 + 0x80;
    }
    return 0;
}
