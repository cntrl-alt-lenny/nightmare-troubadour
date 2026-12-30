typedef struct ScriptMotionCommand ScriptMotionCommand;

typedef struct ScriptMotionItem {
    int id;
    ScriptMotionCommand *command;
    int unk8;
    int unkC;
} ScriptMotionItem;

typedef struct ScriptShared {
    char pad0[0x44];
    ScriptMotionItem items[1]; /* real count unknown */
} ScriptShared;

extern ScriptMotionItem data_0218d838[];
extern ScriptShared gScriptShared;

int Script_FreeMotionSlot(int slot) {
    ScriptShared *shared = &gScriptShared;

    if (data_0218d838[slot].id < 0) {
        return 0;
    }
    shared->items[slot].id = -1;
    return 1;
}
