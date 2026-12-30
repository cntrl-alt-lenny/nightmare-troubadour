#include <nitro/shared_work.h>
/* Keep the reset parameter for the restart. */

#include "../game/card_service.h"
#include "../game/system_start.h"
#include <nitro/mi.h>
#include <nitro/os_irq.h>

extern void OS_HaltForever(void);

void OS_ResetSystem(unsigned int arg) {
    if (BOOT_SOURCE == 2) {
        OS_HaltForever();
    }
    CARD_LockRom((unsigned short)OS_GetLockID());
    MI_StopDma(0);
    MI_StopDma(1);
    MI_StopDma(2);
    MI_StopDma(3);
    OS_SetIrqMask(0x40000);
    OS_ResetRequestIrqMask(-1);
    RESET_PARAMETER = arg;
    OSi_SendToPxi(0x10);
    OSi_DoResetSystem();
}
