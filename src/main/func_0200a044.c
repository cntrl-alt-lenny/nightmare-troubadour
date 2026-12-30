#include "game/save.h"
#include "game/shared_scene.h"

extern SceneStack data_020974f0;

int func_0200a044(void) {
    SceneStack *stack = &data_020974f0;
    int depth = stack->depth;
    SavedScene *scene;

    if (depth == 0) {
        return -1;
    }
    scene = &stack->scenes[depth - 1];
    if (depth >= 2) {
        gSharedState.result = scene->result;
        gSharedState.choice = scene->choice;
        gSharedState.unk038 = scene->unk0c;
    }
    stack->depth--;
    return scene->mode;
}
