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

void func_02048f0c(Thread *thread, Mutex *mutex) {
    Mutex *next = mutex->unk10;
    Mutex *prev = mutex->unkc;

    if (next == 0) {
        thread->unk80 = prev;
    } else {
        next->unkc = prev;
    }
    if (prev == 0) {
        thread->unk7c = next;
    } else {
        prev->unk10 = next;
    }
}
