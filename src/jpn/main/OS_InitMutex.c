#include <nitro/os_thread.h>

void OS_InitMutex(void *mutex) {
    OSMutex *p = mutex;

    p->waiting.waiting = 0;
    p->thread = 0;
    p->count = 0;
}
