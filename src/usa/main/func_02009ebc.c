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

int func_02009ebc(void) {
    SceneStack *stack = &data_02095c30;
    int depth = stack->depth;
    SavedScene *scene;

    if (depth == 0) {
        return -1;
    }
    scene = &stack->scenes[depth - 1];
    if (depth >= 2) {
        gSharedState.result = scene->unk4;
        gSharedState.choice = scene->unk8;
        gSharedState.unk038 = scene->unkc;
    }
    stack->depth--;
    return scene->mode;
}
