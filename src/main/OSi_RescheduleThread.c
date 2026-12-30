#include <nitro/os_thread.h>
#include "game/thread_state.h"

extern int data_021b2dc8;
extern OSThread **data_021b2dcc;
extern void (*data_021b2dd4)(OSThread *old, OSThread *next);
extern int func_02049f4c(void);
extern OSThread *OS_SelectThread(void);
extern int func_02048aa4(OSThread *thread);
extern void func_02048af0(OSThread *thread);

void OSi_RescheduleThread(void) {
    OSThreadInfo *info = &gOsThreadInfo;
    OSThread *old;
    OSThread *next;

    if (data_021b2dc8 != 0) {
        return;
    }
    if (info->unk04 != 0 || func_02049f4c() == 0x12) {
        info->unk00 = 1;
        return;
    }
    old = *data_021b2dcc;
    next = OS_SelectThread();
    if (old == next) {
        return;
    }
    if (next == 0) {
        return;
    }
    if (func_02048aa4(old) != 0) {
        return;
    }
    if (data_021b2dd4 != 0) {
        data_021b2dd4(old, next);
    }
    if (info->onSwitch != 0) {
        info->onSwitch(old, next);
    }
    gOsThreadInfo.current = next;
    func_02048af0(next);
}
