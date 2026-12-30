#include <nitro/os_thread.h>
#include <nitro/os_sync.h>

extern OSMutex *func_0204823c(OSThread *thread);

void func_020482b0(OSThread *thread) {
    if (thread->mutexes.head == 0) {
        return;
    }
    do {
        OSMutex *mutex = func_0204823c(thread);

        mutex->count = 0;
        mutex->thread = 0;
        OS_WakeupThread(&mutex->waiting.waiting);
    } while (thread->mutexes.head != 0);
}
