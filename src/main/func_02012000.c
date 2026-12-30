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
extern int func_02012c4c(int arg0, int arg1);

void func_02012000(int duelist, int duelType, int value) {
    int deck = func_02012c4c(duelist, 1);
    gSharedState.unkb8c = 0;
    gSharedState.unkba0[0] = 0;
    gSharedState.unkba0[1] = deck;
    gSharedState.unkc10 = 0;
    gSharedState.unkc1c = 2;
    gSharedState.unkc14[0] = 0;
    gSharedState.unkc14[1] = 1;
    gSharedState.unkc0c = 0;
    gSharedState.unkb70 = duelType;
    gSharedState.unkb6c = value;
}
