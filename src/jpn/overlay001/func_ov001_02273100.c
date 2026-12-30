#include "../game/shared_scene.h"

extern int (*data_ov001_02277d40[])(void);

int func_ov001_02273100(void) {
    int (*func)(void) = data_ov001_02277d40[gSharedState.step];

    if (func != 0) {
        if (func() != 0) {
            gSharedState.step++;
            gSharedState.part = 0;
        }
        return 0;
    }
    return 1;
}
