#include "../game/wireless_library.h"

extern int OS_DisableIrq(void);
extern int OS_RestoreIrq(int state);
extern int WMi_CheckInitialized(void);
extern void *WMi_GetSystemWork(void);

int func_02052cd4(int port, WmCallback callback, void *arg) {
    int irq = OS_DisableIrq();
    int result = WMi_CheckInitialized();
    WmWork *work;

    if (result != 0) {
        OS_RestoreIrq(irq);
        return result;
    }
    work = WMi_GetSystemWork();
    work->portCallbacks[port] = callback;
    work->portArgs[port] = arg;
    OS_RestoreIrq(irq);
    return 0;
}
