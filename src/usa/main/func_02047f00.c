#include <nitro/shared_work.h>
#include "../game/system_start.h"
#include "game/types.h"

#define CARTRIDGE_SIGNATURE ((const volatile u32 *)0x08000000)

extern int OS_DisableIrq(void);
extern int OS_RestoreIrq(int state);
extern int Os_UnlockCartridgeBus(int lockId);

u32 func_02047f00(void) {
    u32 size;
    int done = 0;
    int id = (u16)OS_GetLockID();
    int locked;
    int irq;

    size = 0;
    while (!done) {
        locked = -1;
        irq = OS_DisableIrq();
        if ((OS_ReadOwnerOfLockWord(CARTRIDGE_BUS_LOCK) & 0x40) != 0
            || (locked = OS_TryLockCartridge(id)) == 0) {
            if (CARTRIDGE_SIGNATURE[0] == 0x544e494e && CARTRIDGE_SIGNATURE[1] == 0x4f444e45) {
                size = 0x01000000;
            } else {
                size = 0x02000000;
            }
            if (locked == 0) {
                Os_UnlockCartridgeBus(id);
                done = 1;
            }
        }
        OS_RestoreIrq(irq);
    }
    return size;
}
