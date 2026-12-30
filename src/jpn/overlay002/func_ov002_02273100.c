#include "../game/shared_scene.h"

extern SceneStep data_ov002_022769f4[];

int func_ov002_02273100(void)
{
    SceneStep step = data_ov002_022769f4[gSharedState.step];

    if (step != 0) {
        if (step() != 0) {
            gSharedState.step += 1;
        }
        return 0;
    }
    return 1;
}
