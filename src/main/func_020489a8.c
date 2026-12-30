typedef struct Thread Thread;
struct Thread {
    char pad0[0x68];
    Thread *next;
    char pad6c[4];
    unsigned int priority;
};

typedef struct ThreadInfo {
    char pad0[0xc];
    Thread *list;
    char pad10[4];
    void *unk14[16];
} ThreadInfo;

extern ThreadInfo data_021b2dd8;

void func_020489a8(Thread *thread) {
    Thread *cur;
    Thread *prev = 0;
    Thread *head = data_021b2dd8.list;

    cur = head;
    while (cur != 0 && cur->priority < thread->priority) {
        prev = cur;
        cur = cur->next;
    }
    if (prev == 0) {
        thread->next = head;
        data_021b2dd8.list = thread;
    } else {
        thread->next = prev->next;
        prev->next = thread;
    }
}
