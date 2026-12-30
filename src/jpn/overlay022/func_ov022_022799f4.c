#include "../game/shared_scene.h"

extern SceneStep data_ov022_0227ca38[];

int func_ov022_022799f4(void)
{
    SceneStep step = data_ov022_0227ca38[gSharedState.step];

    if (step != 0) {
        if (step() != 0) {
            gSharedState.step += 1;
        }
        return 0;
    }
    return 1;
}
