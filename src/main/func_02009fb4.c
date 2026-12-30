typedef unsigned char u8;

typedef struct SavedScene {
    int mode;
    int unk4;
    int unk8;
    int unkc;
} SavedScene;

typedef struct SceneStack {
    SavedScene scenes[8];
    int depth;
} SceneStack;

typedef struct SharedState {
    u8 pad0[0x30];
    int unk30;
    int unk34;
    int unk38;
    u8 pad3c[0xb14];
    int mode;
} SharedState;

extern SceneStack data_020974f0;
extern SharedState gSharedState;

extern int func_0200a044(void);

int func_02009fb4(void) {
    SceneStack *stack = &data_020974f0;
    int depth = stack->depth;
    SavedScene *caller;
    int mode;

    if (depth == 0) {
        return 0;
    }
    caller = &stack->scenes[depth - 1];
    gSharedState.unk30 = caller->unk4;
    gSharedState.unk34 = caller->unk8;
    gSharedState.unk38 = caller->unkc;
    gSharedState.mode = caller[1].mode - 1;

    while ((mode = gSharedState.mode + 1) == 0x21 || mode == 9 || mode == 0xd) {
        gSharedState.mode = func_0200a044() - 1;
    }
    return 1;
}
