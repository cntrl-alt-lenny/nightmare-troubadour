#include "game/scene.h"
#include "game/save.h"
#include "game/shared_scene.h"

extern SceneStep data_02117c78;

extern int func_02009240(void);

void func_02009f6c(void) {
    gSave.sceneStack.depth = 0;
    data_02117c78 = 0;
    gSharedState.unkb50 = 0;
    Scene_SetFunction(func_02009240);
}
