/* Waits until this processor has the lock. The callback runs once it has. */

#include "game/system_start.h"

int Os_LockWord(int lockId, OSLockWord *lock, void (*callback)(void)) {
    return func_02047794(lockId, lock, callback, 0);
}
