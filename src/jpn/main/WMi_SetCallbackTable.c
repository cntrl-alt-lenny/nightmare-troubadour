#include "../game/wireless_library.h"

/* `index` is a command: WM_COMMAND_... */
void WMi_SetCallbackTable(int index, WmCallback callback) {
    gWmSystemWork->callbacks[index] = callback;
}
