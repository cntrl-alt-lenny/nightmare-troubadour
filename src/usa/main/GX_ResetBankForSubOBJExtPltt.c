/* Turn off extended sprite palettes on the sub display before resetting the banks. */

#include "../game/gx_banks.h"
#include "../game/vram_reset.h"

#define REG_DB_DISPCNT (*(volatile unsigned int *)0x04001000)

int GX_ResetBankForSubOBJExtPltt(void) {
    REG_DB_DISPCNT &= ~0x80000000;
    return resetBankForX_(gVramBankState_SubObjExtPltt);
}
