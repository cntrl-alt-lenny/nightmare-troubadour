#include <nitro/os_thread.h>
#include <nitro/os_sync.h>

extern OSMutex *func_02048ee4(OSThread *thread);

void func_02048f54(OSThread *thread) {
    if (thread->mutexes.head == 0) {
        return;
    }
    do {
        OSMutex *mutex = func_02048ee4(thread);

        mutex->count = 0;
        mutex->thread = 0;
        OS_WakeupThread(&mutex->waiting.waiting);
    } while (thread->mutexes.head != 0);
}
