typedef struct Script {
    int unk0;
    const unsigned int *commands;
    int requests;
    char padC[0x60C];
} Script;

typedef struct ScriptPlayer {
    int unk0;
    int current;
} ScriptPlayer;

extern ScriptPlayer gScriptPlayer;
extern Script data_0218a734[];

Script *func_0201ed7c(void) {
    return &data_0218a734[gScriptPlayer.current];
}
