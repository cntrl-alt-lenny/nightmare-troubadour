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

int func_0200a044(void) {
    SceneStack *stack = &data_020974f0;
    int depth = stack->depth;
    SavedScene *scene;

    if (depth == 0) {
        return -1;
    }
    scene = &stack->scenes[depth - 1];
    if (depth >= 2) {
        gSharedState.unk30 = scene->unk4;
        gSharedState.unk34 = scene->unk8;
        gSharedState.unk38 = scene->unkc;
    }
    stack->depth--;
    return scene->mode;
}
