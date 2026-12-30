typedef struct ScriptMotionItem {
    int id;
    int motionData[3];
} ScriptMotionItem;

typedef struct ScriptShared {
    char pad0[0x44];
    ScriptMotionItem items[1]; /* real count unknown */
} ScriptShared;

extern ScriptMotionItem data_0218d838[];
extern ScriptShared gScriptShared;

int func_0201ff04(int slot, int *src, int count) {
    int i;
    ScriptShared *shared = &gScriptShared;

    if (data_0218d838[slot].id < 0) {
        return 0;
    }
    for (i = 0; i < count; i++) {
        shared->items[slot].motionData[i] = src[i];
    }
    return 1;
}
