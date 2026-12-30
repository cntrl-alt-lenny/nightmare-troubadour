#include <nitro/os_sync.h>
#include <nitro/os_thread.h>
typedef unsigned short u16;

extern OSThread **data_021b2dcc;
extern OSThread *data_021b2dec[16];
extern int OS_DisableIrq(void);
extern void func_02048f54(OSThread *thread);
extern void OSi_RemoveThreadFromList(OSThread *thread);
extern void OSi_RescheduleThread(void);
extern void OS_HaltForever(void);

void func_0204867c(void) {
    OSThread *thread;

    OS_DisableIrq();
    thread = *data_021b2dcc;
    func_02048f54(thread);
    OSi_RemoveThreadFromList(thread);
    data_021b2dec[thread->unk6c] = 0;
    thread->state = 2;
    OS_WakeupThread(&thread->joinQueue.waiting);
    OSi_RescheduleThread();
    OS_HaltForever();
}
