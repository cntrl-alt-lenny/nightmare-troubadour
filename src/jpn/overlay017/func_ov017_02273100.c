#include "../game/shared_scene.h"

extern SceneStep data_ov017_02275174[];

int func_ov017_02273100(void)
{
    SceneStep step = data_ov017_02275174[gSharedState.step];

    if (step != 0) {
        if (step() != 0) {
            gSharedState.step += 1;
        }
        return 0;
    }
    return 1;
}
