#include <nitro/io.h>
#include "../game/system_start.h"

void OSi_FreeCartridgeBus(void) {
    volatile unsigned short *p = &REG_EXMEMCNT;
    *p |= 0x80;
}
