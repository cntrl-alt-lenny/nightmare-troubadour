#include "../game/scene.h"

void Scene_SetFunction(SceneStep scene) {
    gSharedState.scene = scene;
    gSharedState.step = 0;
    gSharedState.part = 0;
    gSharedState.unkb5c = 0;
    gSharedState.unkb60 = 0;
}
