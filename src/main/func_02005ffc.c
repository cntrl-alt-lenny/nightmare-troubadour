typedef unsigned char u8;

typedef void (*SceneStep)(void);

typedef struct SharedState {
    SceneStep scene;
    u8 pad4[0xb50];
    int unkb54;
    int unkb58;
    int unkb5c;
    int unkb60;
} SharedState;

extern SharedState gSharedState;

void func_02005ffc(SceneStep scene) {
    gSharedState.scene = scene;
    gSharedState.unkb54 = 0;
    gSharedState.unkb58 = 0;
    gSharedState.unkb5c = 0;
    gSharedState.unkb60 = 0;
}
