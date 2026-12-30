#include "../game/save.h"
#include "../game/shared_scene.h"

extern SceneStack data_02095bd0;

extern int Scene_GetMode(void);

void Scene_RecordCurrent(void) {
    SceneStack *stack = &data_02095bd0;
    int depth = stack->depth;
    SavedScene *scene;

    scene = &stack->scenes[depth];
    scene->mode = Scene_GetMode();
    scene->result = gSharedState.result;
    scene->choice = gSharedState.choice;
    scene->unk0c = gSharedState.unk038;
}
