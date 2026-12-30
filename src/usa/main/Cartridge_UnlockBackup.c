/* Cartridge_UnlockBackup: `lock_id` gives back the card, which it held for target 2. */

#include "../game/save_io.h"

extern void CARDi_UnlockResource(int lockId, int resource);

void Cartridge_UnlockBackup(unsigned short lock_id) {
    CARDi_UnlockResource(lock_id, 0x2);
}
