#include <nitro/os_thread.h>
#include "../game/thread_state.h"

extern int OS_DisableIrq(void);
extern int OS_RestoreIrq(int state);
extern void OSi_RescheduleThread(void);

void OS_WakeupThread(u16 *queue) {
    unsigned int waiting;
    struct OSThread *thread;
    int irq = OS_DisableIrq();

    waiting = *queue;
    if (waiting != 0) {
        for (thread = gOsThreadInfo.list; thread != 0; thread = thread->nextInList) {
            if (waiting & (1 << thread->unk6c)) {
                thread->state = 1;
            }
        }
        *queue = 0;
        OSi_RescheduleThread();
    }
    OS_RestoreIrq(irq);
}
