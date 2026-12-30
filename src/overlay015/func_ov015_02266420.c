#include "game/shared_scene.h"

extern SceneStep data_ov015_0226a1d8[];

int func_ov015_02266420(void)
{
    SceneStep step = data_ov015_0226a1d8[gSharedState.step];

    if (step != 0) {
        if (step() != 0) {
            gSharedState.step += 1;
        }
        return 0;
    }
    return 1;
}
