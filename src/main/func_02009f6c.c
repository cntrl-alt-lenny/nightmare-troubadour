#include "game/save.h"
#include "game/shared_scene.h"

extern int data_02117c78;

extern int func_02009240(void);
extern void Scene_SetFunction(SceneStep scene);

void func_02009f6c(void) {
    gSave.sceneStack.depth = 0;
    data_02117c78 = 0;
    gSharedState.unkb50 = 0;
    Scene_SetFunction(func_02009240);
}
