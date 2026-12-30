#include <nitro/os_thread.h>
OSMutex *func_0204827c(OSThread *thread) {
    OSMutex *first = thread->mutexes.head;
    OSMutex *next = first->next;

    if (next == 0) {
        thread->mutexes.tail = 0;
    } else {
        next->prev = 0;
    }
    thread->mutexes.head = next;
    return first;
}
