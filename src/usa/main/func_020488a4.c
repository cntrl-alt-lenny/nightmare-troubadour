#include <nitro/shared_work.h>
#include "../game/system_start.h"

extern void *func_02048668(unsigned int area);

extern int data_021b0f64;
extern unsigned int func_02048750(unsigned int area);
extern unsigned int func_02047fd4(void);
extern void func_02048a84(unsigned int region);
extern void func_02048a8c(unsigned int region);

void func_020488a4(void) {
    OS_SetArenaHi(2, func_02048750(2));
    OS_SetArenaLo(2, (unsigned int)func_02048668(2));

    if (data_021b0f64 != 0 && BOOT_SOURCE != 2 && (func_02047fd4() & 3) != 1) {
        return;
    }
    func_02048a84(0x0200002b);
    func_02048a8c(0x023e0021);
}
