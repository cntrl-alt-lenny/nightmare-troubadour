#include "../game/shared_scene.h"

extern SceneStep data_ov019_02274ba0[];

int func_ov019_02273100(void)
{
    SceneStep step = data_ov019_02274ba0[gSharedState.step];

    if (step != 0) {
        if (step() != 0) {
            gSharedState.step += 1;
        }
        return 0;
    }
    return 1;
}
