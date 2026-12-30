#include "../game/shared_scene.h"

typedef int (*StepFunc)(void);
extern StepFunc data_ov022_0227ea4c[];

int func_ov022_022752e0(void) {
    StepFunc step = data_ov022_0227ea4c[gSharedState.step];

    if (step != 0) {
        if (step() != 0) {
            gSharedState.step++;
        }
        return 0;
    }
    return 1;
}
