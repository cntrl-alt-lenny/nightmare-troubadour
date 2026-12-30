#include <nitro/shared_work.h>
#include "game/system_start.h"

extern int data_021b3020;
extern void *Os_GetInitialArenaHigh(unsigned int area);
extern unsigned int func_02048c3c(void);
extern void func_020496c8(unsigned int region);
extern void func_020496d0(unsigned int region);

void func_020494e8(void) {
    OS_SetArenaHi(2, (unsigned int)Os_GetInitialArenaHigh(2));
    OS_SetArenaLo(2, (unsigned int)Os_GetInitialArenaLow(2));

    if (data_021b3020 != 0 && BOOT_SOURCE != 2 && (func_02048c3c() & 3) != 1) {
        return;
    }
    func_020496c8(0x0200002b);
    func_020496d0(0x023e0021);
}
