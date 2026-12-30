typedef struct ScriptPlayer {
    int unk0;
    int current;
    int unk8;
    char padC[0x30C8];
} ScriptPlayer;

extern ScriptPlayer gScriptPlayer;

int func_0201eda0(void) {
    return gScriptPlayer.unk8;
}
