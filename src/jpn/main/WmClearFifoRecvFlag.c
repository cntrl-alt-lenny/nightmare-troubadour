#include <nitro/shared_work.h>
#include "../game/wireless_library.h"

void WmClearFifoRecvFlag(void) {
    unsigned short *p = WM_FIFO_FLAGS;
    if (*p & 1) {
        *p &= ~1;
    }
}
