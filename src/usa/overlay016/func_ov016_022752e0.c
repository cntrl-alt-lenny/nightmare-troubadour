#include "../game/shared_scene.h"

extern SceneStep data_ov016_0227f894[];

int func_ov016_022752e0(void)
{
    SceneStep step = data_ov016_0227f894[gSharedState.step];

    if (step != 0) {
        if (step() != 0) {
            gSharedState.step += 1;
        }
        return 0;
    }
    return 1;
}
