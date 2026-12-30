#include <nitro/os_thread.h>
#include "../game/thread_state.h"

extern int data_021b0c0c;
extern OSThread **data_021b0c10;
extern void (*data_021b0c18)(OSThread *old, OSThread *next);
extern int func_020492c8(void);
extern OSThread *OS_SelectThread(void);
extern int func_02047dfc(OSThread *thread);
extern void func_02047e48(OSThread *thread);

void OSi_RescheduleThread(void) {
    OSThreadInfo *info = &gOsThreadInfo;
    OSThread *old;
    OSThread *next;

    if (data_021b0c0c != 0) {
        return;
    }
    if (info->unk04 != 0 || func_020492c8() == 0x12) {
        info->unk00 = 1;
        return;
    }
    old = *data_021b0c10;
    next = OS_SelectThread();
    if (old == next) {
        return;
    }
    if (next == 0) {
        return;
    }
    if (func_02047dfc(old) != 0) {
        return;
    }
    if (data_021b0c18 != 0) {
        data_021b0c18(old, next);
    }
    if (info->onSwitch != 0) {
        info->onSwitch(old, next);
    }
    gOsThreadInfo.current = next;
    func_02047e48(next);
}
