#include "../game/shared_scene.h"

extern SceneStep data_ov015_02280c88[];

int func_ov015_022752e8(void)
{
    SceneStep step = data_ov015_02280c88[gSharedState.step];

    if (step != 0) {
        if (step() != 0) {
            gSharedState.step += 1;
        }
        return 0;
    }
    return 1;
}
