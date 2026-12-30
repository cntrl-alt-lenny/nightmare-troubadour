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

extern SceneStack data_02095bd0;

extern int Scene_GetMode(void);

void Scene_RecordCurrent(void) {
    SceneStack *stack = &data_02095bd0;
    int depth = stack->depth;
    SavedScene *scene;

    scene = &stack->scenes[depth];
    scene->mode = Scene_GetMode();
    scene->unk4 = gSharedState.result;
    scene->unk8 = gSharedState.choice;
    scene->unkc = gSharedState.unk038;
}
