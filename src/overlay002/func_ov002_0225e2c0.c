#include "game/shared_scene.h"

extern SceneStep data_ov002_02261bb4[];

int func_ov002_0225e2c0(void)
{
    SceneStep step = data_ov002_02261bb4[gSharedState.step];

    if (step != 0) {
        if (step() != 0) {
            gSharedState.step += 1;
        }
        return 0;
    }
    return 1;
}
