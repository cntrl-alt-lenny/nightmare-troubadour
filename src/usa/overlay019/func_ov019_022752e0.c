#include "../game/shared_scene.h"

extern SceneStep data_ov019_02276dc0[];

int func_ov019_022752e0(void)
{
    SceneStep step = data_ov019_02276dc0[gSharedState.step];

    if (step != 0) {
        if (step() != 0) {
            gSharedState.step += 1;
        }
        return 0;
    }
    return 1;
}
