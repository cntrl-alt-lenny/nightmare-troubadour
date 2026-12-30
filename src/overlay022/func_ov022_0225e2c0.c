#include "game/shared_scene.h"

typedef int (*StepFunc)(void);
extern StepFunc data_ov022_02267aec[];

int func_ov022_0225e2c0(void) {
    StepFunc step = data_ov022_02267aec[gSharedState.step];

    if (step != 0) {
        if (step() != 0) {
            gSharedState.step++;
        }
        return 0;
    }
    return 1;
}
