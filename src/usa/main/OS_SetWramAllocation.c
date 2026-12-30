#include "../game/system_start.h"

#define REG_WRAMCNT (*(volatile unsigned char *)0x04000247)

void OS_SetWramAllocation(unsigned int v) {
    REG_WRAMCNT = (unsigned char)v;
}
