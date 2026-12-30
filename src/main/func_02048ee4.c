typedef struct Mutex {
    char pad0[0xc];
    struct Mutex *unkc;
    struct Mutex *unk10;
} Mutex;

typedef struct Thread {
    char pad0[0x7c];
    Mutex *unk7c;
    Mutex *unk80;
} Thread;

Mutex *func_02048ee4(Thread *thread) {
    Mutex *first = thread->unk7c;
    Mutex *next = first->unk10;

    if (next == 0) {
        thread->unk80 = 0;
    } else {
        next->unkc = 0;
    }
    thread->unk7c = next;
    return first;
}
