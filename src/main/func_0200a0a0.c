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
} SharedState;

extern SceneStack data_020974f0;
extern SharedState gSharedState;

extern int func_0200a130(void);

void func_0200a0a0(void) {
    SceneStack *stack = &data_020974f0;
    int depth = stack->depth;
    SavedScene *scene;

    scene = &stack->scenes[depth];
    scene->mode = func_0200a130();
    scene->unk4 = gSharedState.unk30;
    scene->unk8 = gSharedState.unk34;
    scene->unkc = gSharedState.unk38;
}
