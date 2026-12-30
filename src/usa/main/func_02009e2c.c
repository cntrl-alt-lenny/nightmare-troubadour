#include "../game/shared_scene.h"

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

extern SceneStack data_02095c30;

extern int func_02009ebc(void);

int func_02009e2c(void) {
    SceneStack *stack = &data_02095c30;
    int depth = stack->depth;
    SavedScene *caller;
    int mode;

    if (depth == 0) {
        return 0;
    }
    caller = &stack->scenes[depth - 1];
    gSharedState.result = caller->unk4;
    gSharedState.choice = caller->unk8;
    gSharedState.unk038 = caller->unkc;
    gSharedState.unkb50 = caller[1].mode - 1;

    while ((mode = gSharedState.unkb50 + 1) == 0x21 || mode == 9 || mode == 0xd) {
        gSharedState.unkb50 = func_02009ebc() - 1;
    }
    return 1;
}
