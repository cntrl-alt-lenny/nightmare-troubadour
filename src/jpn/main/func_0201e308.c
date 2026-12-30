#include "../game/shared_scene.h"

typedef int (*StepFunc)(void);
extern StepFunc data_02068ce8[];

int func_0201e308(void) {
    StepFunc step = data_02068ce8[gSharedState.step];

    if (step != 0) {
        if (step() != 0) {
            gSharedState.step++;
        }
        return 0;
    }
    return 1;
}
