#include "../game/shared_scene.h"

extern SceneStep data_ov011_02282a68[];

int func_ov011_02275334(void)
{
    SceneStep step = data_ov011_02282a68[gSharedState.step];

    if (step != 0) {
        if (step() != 0) {
            gSharedState.step += 1;
        }
        return 0;
    }
    return 1;
}
