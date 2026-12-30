typedef unsigned char u8;

typedef void (*SceneStep)(void);

typedef struct SharedState {
    SceneStep scene;
    u8 pad4[0xb4c];
    int mode;
    int unkb54;
} SharedState;

extern SharedState gSharedState;

int func_0200a130(void) {
    return gSharedState.mode;
}
