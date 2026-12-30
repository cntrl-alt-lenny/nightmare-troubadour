#include <nitro/os_thread.h>
#include "../game/thread_state.h"

extern int data_021b0d0c;
extern OSThread **data_021b0d10;
extern void (*data_021b0d18)(OSThread *old, OSThread *next);
extern int func_02049308(void);
extern OSThread *OS_SelectThread(void);
extern int func_02047e3c(OSThread *thread);
extern void func_02047e88(OSThread *thread);

void OSi_RescheduleThread(void) {
    OSThreadInfo *info = &gOsThreadInfo;
    OSThread *old;
    OSThread *next;

    if (data_021b0d0c != 0) {
        return;
    }
    if (info->unk04 != 0 || func_02049308() == 0x12) {
        info->unk00 = 1;
        return;
    }
    old = *data_021b0d10;
    next = OS_SelectThread();
    if (old == next) {
        return;
    }
    if (next == 0) {
        return;
    }
    if (func_02047e3c(old) != 0) {
        return;
    }
    if (data_021b0d18 != 0) {
        data_021b0d18(old, next);
    }
    if (info->onSwitch != 0) {
        info->onSwitch(old, next);
    }
    gOsThreadInfo.current = next;
    func_02047e88(next);
}
