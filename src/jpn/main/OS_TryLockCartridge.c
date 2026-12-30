#include <nitro/shared_work.h>
#include "../game/system_start.h"

struct OSLockWord;

int OS_TryLockCartridge(int lockId) {
    return OSi_DoTryLockByWord(lockId, CARTRIDGE_BUS_LOCK, OSi_AllocateCartridgeBus,
                               1);
}
