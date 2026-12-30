typedef struct OSMutex OSMutex;

struct OSMutex {
    char pad0[0xc];
    OSMutex *prev;
    OSMutex *next;
};

typedef struct {
    char pad0[0x7c];
    OSMutex *head;
    OSMutex *tail;
} OSThread;

void func_02048f30(OSThread *thread, OSMutex *mutex) {
    OSMutex *last = thread->tail;

    if (last == 0) {
        thread->head = mutex;
    } else {
        last->next = mutex;
    }
    mutex->prev = last;
    mutex->next = 0;
    thread->tail = mutex;
}
