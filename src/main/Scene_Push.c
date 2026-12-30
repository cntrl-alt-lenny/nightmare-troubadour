#include "game/save.h"
#include "game/scene.h"

/* Saves the current scene mode, to return to it later, with result and choice as they are now. */
void Scene_Push(void) {
    SceneStack *stack = &gSave.sceneStack;
    u32 depth = stack->depth;
    SavedScene *scene;

    stack->depth = depth + 1;
    scene = &stack->scenes[depth];
    scene->mode = Scene_GetMode();
    scene->result = gSharedState.result;
    scene->choice = gSharedState.choice;
    scene->unk0c = gSharedState.unk038;
}
