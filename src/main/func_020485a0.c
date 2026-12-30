typedef unsigned short u16;

typedef struct OSThread {
    char pad0[0x64];
    int unk64;
    struct OSThread *unk68;
    int unk6c;
} OSThread;

typedef struct ThreadInfo {
    char pad0[0xc];
    OSThread *unkc;
} ThreadInfo;

extern ThreadInfo data_021b2dd8;
extern int OS_DisableIrq(void);
extern int OS_RestoreIrq(int state);
extern void OSi_RescheduleThread(void);

void func_020485a0(u16 *queue) {
    unsigned int waiting;
    OSThread *thread;
    int irq = OS_DisableIrq();

    waiting = *queue;
    if (waiting != 0) {
        for (thread = data_021b2dd8.unkc; thread != 0; thread = thread->unk68) {
            if (waiting & (1 << thread->unk6c)) {
                thread->unk64 = 1;
            }
        }
        *queue = 0;
        OSi_RescheduleThread();
    }
    OS_RestoreIrq(irq);
}
