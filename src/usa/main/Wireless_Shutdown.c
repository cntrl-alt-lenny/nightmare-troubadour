#include <nitro/os_thread.h>
#include "game/wireless.h"

enum { MODE_STOP, MODE_SHUTDOWN, MODE_RESET, MODE_SEARCH, MODE_PARENT, MODE_CHILD };

extern void VBlank_SetWirelessCallback(void (*callback)(void));
typedef void (*TraceFunc)(const char *format, ...);
extern void Wh_SetLog(TraceFunc callback);
extern int Wh_GetState(void);
extern void VBlankIntrWait(void);

extern int gWirelessMode;

BOOL Wireless_IsRunning(void);

void Wireless_Update(void);

/* Ends the connection and waits until that is done. */
void Wireless_Shutdown(void) {
    Wh_SetLog(0);
    VBlank_SetWirelessCallback(0);
    if (Wireless_IsRunning() == 0) return;
    gWirelessMode = MODE_SHUTDOWN;
    Wireless_Update();
    while (Wh_GetState() == WH_SYSSTATE_BUSY) VBlankIntrWait();
}
