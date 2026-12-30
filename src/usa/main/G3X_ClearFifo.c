#include "../game/dma.h"
#include "../game/display_load.h"

extern void GXi_NopClearFifo128_(void *reg);

void G3X_ClearFifo(void) {
    GXi_NopClearFifo128_((void *)GX_FIFO_ADDRESS);
    while (REG_GXSTAT & 0x8000000) {
    }
}
