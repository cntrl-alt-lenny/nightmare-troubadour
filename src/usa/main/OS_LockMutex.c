#include <nitro/os_sync.h>
#include <nitro/os_thread.h>
#include "../game/thread_state.h"
#include <nitro/os_irq.h>

extern void func_020482c8(OSThread *thread, OSMutex *mutex);

/* Waits until the mutex is free. The thread that holds it may lock it again: count says how
 * often. */
void OS_LockMutex(void *object) {
    OSMutex *mutex = object;
    int irq;
    OSThread *thread;

    irq = OS_DisableIrq();
    thread = gOsThreadInfo.current;
    for (;;) {
        if (mutex->thread == NULL) {
            mutex->thread = thread;
            mutex->count++;
            func_020482c8(thread, mutex);
            break;
        }
        if (mutex->thread == thread) {
            mutex->count++;
            break;
        }
        thread->wantedMutex = mutex;
        OS_SleepThread(&mutex->waiting.waiting);
        thread->wantedMutex = NULL;
    }
    OS_RestoreIrq(irq);
}
