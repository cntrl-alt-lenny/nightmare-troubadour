#include <nitro/shared_work.h>
/* OS_GetArenaLo: read from NDS IPC region — `*(0x27ffda0 + idx*4)`. */

#include "../game/system_start.h"

unsigned int OS_GetArenaLo(unsigned int idx) {
    return ARENA_LO[idx];
}
