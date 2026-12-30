#include "game/shared_scene.h"

typedef int (*StepFunc)(void);
extern StepFunc data_02069968[];

int func_0201e4f8(void) {
    StepFunc step = data_02069968[gSharedState.step];

    if (step != 0) {
        if (step() != 0) {
            gSharedState.step++;
        }
        return 0;
    }
    return 1;
}
