#include "../game/shared_scene.h"

extern SceneStep data_ov015_02281120[];

int func_ov015_0227d484(void)
{
    SceneStep step = data_ov015_02281120[gSharedState.step];

    if (step != 0) {
        if (step() != 0) {
            gSharedState.step += 1;
        }
        return 0;
    }
    return 1;
}
