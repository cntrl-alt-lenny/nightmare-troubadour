#include <nitro/shared_work.h>
/* OS_GetArenaHi: read from NDS IPC region — `*(0x27ffdc4 + idx*4)`. */

#include "../game/system_start.h"

unsigned int OS_GetArenaHi(unsigned int idx) {
    return ARENA_HI[idx];
}
