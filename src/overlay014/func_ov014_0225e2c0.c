#include "game/shared_scene.h"

extern SceneStep data_ov014_0225fd6c[];

int func_ov014_0225e2c0(void)
{
    SceneStep step = data_ov014_0225fd6c[gSharedState.step];

    if (step != 0) {
        if (step() != 0) {
            gSharedState.step += 1;
        }
        return 0;
    }
    return 1;
}
