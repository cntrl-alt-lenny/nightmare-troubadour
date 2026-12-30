#include <nitro/os_thread.h>
#include "../game/thread_state.h"
#include <nitro/os_irq.h>

typedef void (*SwitchThreadCallback)(OSThread *from, OSThread *to);

SwitchThreadCallback OS_SetSwitchThreadCallback(SwitchThreadCallback callback) {
    int saved = OS_DisableIrq();
    SwitchThreadCallback previous = gOsThreadInfo.onSwitch;
    gOsThreadInfo.onSwitch = callback;
    OS_RestoreIrq(saved);
    return previous;
}
