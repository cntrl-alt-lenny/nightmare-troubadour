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
} ThreadInfo;

extern ThreadInfo data_021b2dd8;
extern Thread data_021b2e2c;
extern int OS_DisableIrq(void);
extern int OS_RestoreIrq(int state);
extern void func_020489a8(Thread *thread);
extern void OSi_RescheduleThread(void);

int func_020483ac(Thread *thread, unsigned int priority) {
    Thread *cur = data_021b2dd8.list;
    Thread *prev = 0;
    int irq = OS_DisableIrq();

    while (cur != 0 && cur != thread) {
        prev = cur;
        cur = cur->next;
    }
    if (cur == 0 || cur == &data_021b2e2c) {
        OS_RestoreIrq(irq);
        return 0;
    }
    if (cur->priority != priority) {
        if (prev == 0) {
            data_021b2dd8.list = thread->next;
        } else {
            prev->next = thread->next;
        }
        thread->priority = priority;
        func_020489a8(thread);
        OSi_RescheduleThread();
    }
    OS_RestoreIrq(irq);
    return 1;
}
