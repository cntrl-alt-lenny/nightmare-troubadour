#include "../game/pxi_callbacks.h"
#include "../game/wireless_library.h"

extern int WMi_CheckInitialized(void);
extern int WMi_CheckStateEx(int count, ...);

int func_020526f8(void) {
    int result;

    if (WMi_CheckInitialized() != 0) {
        return 3;
    }
    result = WMi_CheckStateEx(1, 0);
    if (result != 0) {
        return result;
    }
    WmClearFifoRecvFlag();
    PXI_SetFifoRecvCallback(0xa, 0);
    gWmSystemWork = 0;
    gWmInitialized = 0;
    return 0;
}
