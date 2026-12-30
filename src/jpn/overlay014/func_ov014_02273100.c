#include "../game/shared_scene.h"

extern SceneStep data_ov014_02274bf8[];

int func_ov014_02273100(void)
{
    SceneStep step = data_ov014_02274bf8[gSharedState.step];

    if (step != 0) {
        if (step() != 0) {
            gSharedState.step += 1;
        }
        return 0;
    }
    return 1;
}
