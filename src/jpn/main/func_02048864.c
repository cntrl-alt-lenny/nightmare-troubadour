#include <nitro/shared_work.h>
#include "../game/system_start.h"

extern void *func_02048628(unsigned int area);

extern int data_021b0e64;
extern unsigned int func_02048710(unsigned int area);
extern unsigned int func_02047f94(void);
extern void func_02048a44(unsigned int region);
extern void func_02048a4c(unsigned int region);

void func_02048864(void) {
    OS_SetArenaHi(2, func_02048710(2));
    OS_SetArenaLo(2, (unsigned int)func_02048628(2));

    if (data_021b0e64 != 0 && BOOT_SOURCE != 2 && (func_02047f94() & 3) != 1) {
        return;
    }
    func_02048a44(0x0200002b);
    func_02048a4c(0x023e0021);
}
