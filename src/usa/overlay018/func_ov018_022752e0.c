#include "../game/shared_scene.h"

extern SceneStep data_ov018_02277098[];

int func_ov018_022752e0(void)
{
    SceneStep step = data_ov018_02277098[gSharedState.step];

    if (step != 0) {
        if (step() != 0) {
            gSharedState.step += 1;
        }
        return 0;
    }
    return 1;
}
