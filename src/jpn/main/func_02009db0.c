#include "../game/scene.h"
#include "../game/save.h"
#include "../game/shared_scene.h"

extern SceneStep data_02116358;

extern int func_02009084(void);

void func_02009db0(void) {
    gSave.sceneStack.depth = 0;
    data_02116358 = 0;
    gSharedState.unkb50 = 0;
    Scene_SetFunction(func_02009084);
}
