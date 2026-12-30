#include "../game/shared_scene.h"

extern SceneStep data_ov015_0227eee0[];

int func_ov015_0227b2a4(void)
{
    SceneStep step = data_ov015_0227eee0[gSharedState.step];

    if (step != 0) {
        if (step() != 0) {
            gSharedState.step += 1;
        }
        return 0;
    }
    return 1;
}
