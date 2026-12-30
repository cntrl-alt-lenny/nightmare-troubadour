#include "../game/dma.h"
#include "../game/display_load.h"

int G3X_GetMtxStackLevelPV(int *level) {
    volatile unsigned *reg = &REG_GXSTAT;

    if (*reg & 0x4000) {
        return -1;
    }
    *level = (*reg & 0x1f00) >> 8;
    return 0;
}
