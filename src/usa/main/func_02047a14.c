#include <nitro/os_sync.h>
#include <nitro/os_thread.h>
typedef unsigned short u16;

extern OSThread **data_021b0d10;
extern OSThread *data_021b0d30[16];
extern int OS_DisableIrq(void);
extern void func_020482f0(OSThread *thread);
extern void OSi_RemoveThreadFromList(OSThread *thread);
extern void OSi_RescheduleThread(void);
extern void OS_HaltForever(void);

void func_02047a14(void) {
    OSThread *thread;

    OS_DisableIrq();
    thread = *data_021b0d10;
    func_020482f0(thread);
    OSi_RemoveThreadFromList(thread);
    data_021b0d30[thread->unk6c] = 0;
    thread->state = 2;
    OS_WakeupThread(&thread->joinQueue.waiting);
    OSi_RescheduleThread();
    OS_HaltForever();
}
