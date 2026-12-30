#include "../game/wireless_library.h"
extern int WMi_CheckStateEx(int count, ...);

int WMi_StartParentEx(WmCallback callback, int option) {
    int result = WMi_CheckStateEx(1, 2);

    if (result != 0) {
        return result;
    }
    WMi_SetCallbackTable(8, callback);
    result = WMi_SendCommand(8, 1, option);
    return (result == 0) ? 2 : result;
}
