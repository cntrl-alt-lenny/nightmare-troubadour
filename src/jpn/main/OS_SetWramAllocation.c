/* OS_SetWramAllocation: write NDS hardware MMIO at 0x4000247. 3-insn 0x10 byte function. */

#include "../game/system_start.h"

#define REG_4000247 (*(volatile unsigned char *)0x4000247)

void OS_SetWramAllocation(unsigned int v) {
    REG_4000247 = (unsigned char)v;
}
