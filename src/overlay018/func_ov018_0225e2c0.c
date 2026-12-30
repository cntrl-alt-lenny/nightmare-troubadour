#include "game/shared_scene.h"

extern SceneStep data_ov018_022600cc[];

int func_ov018_0225e2c0(void)
{
    SceneStep step = data_ov018_022600cc[gSharedState.step];

    if (step != 0) {
        if (step() != 0) {
            gSharedState.step += 1;
        }
        return 0;
    }
    return 1;
}
