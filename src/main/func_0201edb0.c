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

int func_0201edb0(int request) {
    Script *script = &data_0218a734[gScriptPlayer.current];

    script->requests |= request;
    return script->commands != 0;
}
