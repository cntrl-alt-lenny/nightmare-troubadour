#include "../game/power.h"

#include <nitro/pm.h>

int PM_ForceToPowerOff(void) {
    int out;
    int r = func_0204fe88(PMi_DummyCallback, &out);

    if (r != 0) {
        return r;
    }
    PMi_WaitBusy();
    return out;
}
