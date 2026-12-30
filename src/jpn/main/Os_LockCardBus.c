#include "../game/system_start.h"

#define CARD_BUS_LOCK ((OSLockWord *)0x027fffe0) /* an OSLockWord that both processors use */

/* Waits for the bus of the game card and takes it for this processor. */
int Os_LockCardBus(int lockId) {
    return Os_LockWord(lockId, CARD_BUS_LOCK, OSi_AllocateCardBus);
}
