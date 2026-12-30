#include "../game/scene.h"
#include "../game/save.h"
#include "../game/shared_scene.h"

extern SceneStep data_021163b8;

extern int func_020090b8(void);

void func_02009de4(void) {
    gSave.sceneStack.depth = 0;
    data_021163b8 = 0;
    gSharedState.unkb50 = 0;
    Scene_SetFunction(func_020090b8);
}
