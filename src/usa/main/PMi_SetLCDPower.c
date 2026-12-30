#include "../game/scene2d.h"
#include <nitro/shared_work.h>
#include "../game/power_state.h"
#include "../game/power.h"

int PMi_SetLCDPower(int mode, int a, int skip, int flag) {
    if (mode != 0) {
        if (mode == 1) {
            if (skip == 0 && (unsigned int)(SHARED_FRAME_COUNT - gPmLcdOffFrame) <= 7) {
                return 0;
            }
            if (a != 0) {
                if (flag != 0) {
                    Pm_SetLed(a);
                } else {
                    PMi_SetLEDAsync(a, 0, 0);
                }
            }
            REG_POWCNT1 |= 1;
        }
    } else {
        REG_POWCNT1 &= ~1;
        gPmLcdOffFrame = SHARED_FRAME_COUNT;
        if (a != 0) {
            if (flag != 0) {
                Pm_SetLed(a);
            } else {
                PMi_SetLEDAsync(a, 0, 0);
            }
        }
    }
    return 1;
}
