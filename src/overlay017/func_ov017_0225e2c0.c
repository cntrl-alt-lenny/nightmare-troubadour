#include "game/shared_scene.h"

extern SceneStep data_ov017_02260574[];

int func_ov017_0225e2c0(void)
{
    SceneStep step = data_ov017_02260574[gSharedState.step];

    if (step != 0) {
        if (step() != 0) {
            gSharedState.step += 1;
        }
        return 0;
    }
    return 1;
}
