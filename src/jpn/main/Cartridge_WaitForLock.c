#include <nitro/shared_work.h>
/* Cartridge_WaitForLock: takes the slot, and returns with interrupts off. */
#include "../game/system_start.h"
#include "../game/cartridge_slot.h"
#include <nitro/os_irq.h>

extern void WaitByLoop(int count);

struct OSLockWord;

void Cartridge_WaitForLock(int lockId, CartridgeLock *lock) {
    for (;;) {
        lock->irq = OS_DisableIrq();
        /* this processor's lock numbers have bit 6 */
        lock->wasLocked = OS_ReadOwnerOfLockWord(CARTRIDGE_BUS_LOCK) & 0x40;
        if (lock->wasLocked != 0) {
            return;
        }
        if (OS_TryLockCartridge(lockId) == 0) {
            return;
        }
        OS_RestoreIrq(lock->irq);
        WaitByLoop(1);
    }
}
