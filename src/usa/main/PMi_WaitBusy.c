#include <nitro/pm.h>
#include "../game/power.h"

void PMi_WaitBusy(void) {
    const volatile int *busy = &gPmiWork.busy;

    while (*busy != 0) {
    }
}
