#include "game/shared_scene.h"

extern SceneStep data_ov022_02267d04[];

int func_ov022_02264c60(void)
{
    SceneStep step = data_ov022_02267d04[gSharedState.step];

    if (step != 0) {
        if (step() != 0) {
            gSharedState.step += 1;
        }
        return 0;
    }
    return 1;
}
