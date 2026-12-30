#include <nitro/shared_work.h>
#include "../game/system_start.h"

/* Returns 0, or -2 when lockId does not hold the bus of the cartridge slot. */
int Os_UnlockCartridgeBus(int lockId) {
    return OSi_DoUnlockByWord(lockId, CARTRIDGE_BUS_LOCK, OSi_FreeCartridgeBus, 1);
}
