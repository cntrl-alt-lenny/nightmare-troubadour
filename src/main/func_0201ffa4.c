typedef struct {
    int unk0;
    int unk4;
    int unk8;
    int unkC;
} ScriptItem;

typedef struct {
    char pad0[0x44];
    ScriptItem items[0x100];
} ScriptShared;

extern ScriptShared gScriptShared;

int func_0201ffa4(int startFrame) {
    ScriptShared *shared = &gScriptShared;
    int i = 1;

    while (i < 0x100) {
        if (shared->items[i].unk0 < 0) {
            break;
        }
        i++;
    }
    if (i == 0x100) {
        return -1;
    }
    shared->items[i].unk0 = startFrame;
    return i;
}
