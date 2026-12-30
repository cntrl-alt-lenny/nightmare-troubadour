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

ScriptMotionCommand **func_0201fec4(int index, int *startFrame) {
    ScriptShared *shared = &gScriptShared;

    if (data_0218d838[index].id < 0) {
        return 0;
    }
    if (startFrame != 0) {
        *startFrame = shared->items[index].id;
    }
    return &shared->items[index].command;
}
