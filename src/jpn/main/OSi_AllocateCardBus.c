#include <nitro/io.h>
#include "../game/system_start.h"

void OSi_AllocateCardBus(void) {
    volatile unsigned short *p = &REG_EXMEMCNT;
    *p &= ~0x800u;
}
