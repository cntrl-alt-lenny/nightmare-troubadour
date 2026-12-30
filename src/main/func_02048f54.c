typedef struct ThreadQueue {
    void *head;
} ThreadQueue;

typedef struct Mutex {
    ThreadQueue queue;
    void *unk4;
    int unk8;
    struct Mutex *unkc;
    struct Mutex *unk10;
} Mutex;

typedef struct Thread {
    char pad0[0x7c];
    Mutex *unk7c;
    Mutex *unk80;
} Thread;

extern Mutex *func_02048ee4(Thread *thread);
extern void OS_WakeupThread(ThreadQueue *queue);

void func_02048f54(Thread *thread) {
    if (thread->unk7c == 0) {
        return;
    }
    do {
        Mutex *mutex = func_02048ee4(thread);

        mutex->unk8 = 0;
        mutex->unk4 = 0;
        OS_WakeupThread(&mutex->queue);
    } while (thread->unk7c != 0);
}
