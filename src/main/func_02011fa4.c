typedef struct {
    char pad0[0xb6c];
    int unkb6c;
    int unkb70;
    int unkb74;
    char padb78[0x14];
    int unkb8c;
    int unkb90;
    char padb94[4];
    int unkb98[2];
    int unkba0[2];
    char padba8[0x64];
    int unkc0c;
    int unkc10;
    int unkc14[2];
    int unkc1c;
} SharedState;

extern SharedState gSharedState;

void func_02011fa4(int puzzle, int level) {
    gSharedState.unkb8c = 0;
    gSharedState.unkb98[0] = 0;
    gSharedState.unkb98[1] = 0x11;
    gSharedState.unkc10 = 0;
    gSharedState.unkc1c = 0;
    gSharedState.unkc14[0] = 0;
    gSharedState.unkc14[1] = 1;
    gSharedState.unkb70 = 3;
    gSharedState.unkb74 = puzzle;
    gSharedState.unkb6c = 0xe;
    gSharedState.unkb90 = level;
}
