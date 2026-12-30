#include <nitro/os_thread.h>
typedef unsigned short u16;

extern OSThread **data_021b0d10;
extern int OS_DisableIrq(void);
extern int OS_RestoreIrq(int state);
extern void OSi_RescheduleThread(void);

void OS_SleepThread(u16 *queue) {
    int irq = OS_DisableIrq();
    OSThread *thread = *data_021b0d10;

    if (queue != 0) {
        *queue |= (u16)(1 << thread->unk6c);
    }
    thread->state = 0;
    OSi_RescheduleThread();
    OS_RestoreIrq(irq);
}
