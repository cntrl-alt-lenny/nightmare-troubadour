#include "../game/os_state.h"
#include "../game/system_start.h"

extern void *func_02048668(unsigned int area);

extern unsigned int func_02048750(unsigned int idx);

void OS_InitArena(void) {
    unsigned int t;

    if (gOsArenaInitialized != 0) {
        return;
    }
    gOsArenaInitialized = 1;

    t = func_02048750(0);
    OS_SetArenaHi(0, t);
    t = (unsigned int)func_02048668(0);
    OS_SetArenaLo(0, t);

    OS_SetArenaLo(2, 0);
    OS_SetArenaHi(2, 0);

    t = func_02048750(3);
    OS_SetArenaHi(3, t);
    t = (unsigned int)func_02048668(3);
    OS_SetArenaLo(3, t);

    t = func_02048750(4);
    OS_SetArenaHi(4, t);
    t = (unsigned int)func_02048668(4);
    OS_SetArenaLo(4, t);

    t = func_02048750(5);
    OS_SetArenaHi(5, t);
    t = (unsigned int)func_02048668(5);
    OS_SetArenaLo(5, t);

    t = func_02048750(6);
    OS_SetArenaHi(6, t);
    t = (unsigned int)func_02048668(6);
    OS_SetArenaLo(6, t);
}
