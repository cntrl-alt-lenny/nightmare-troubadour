typedef struct Script {
    int unk0;
    const unsigned int *commands;
    int requests;
    char padC[0x60C];
} Script;

int func_0201edf0(Script *script) {
    return script->commands != 0;
}
