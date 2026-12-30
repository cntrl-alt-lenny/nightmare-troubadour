typedef unsigned short u16;

typedef struct OSThread {
    char pad0[0x64];
    int unk64;
    struct OSThread *unk68;
    int unk6c;
} OSThread;

extern OSThread **data_021b2dcc;
extern int OS_DisableIrq(void);
extern int OS_RestoreIrq(int state);
extern void OSi_RescheduleThread(void);

void OS_SleepThread(u16 *queue) {
    int irq = OS_DisableIrq();
    OSThread *thread = *data_021b2dcc;

    if (queue != 0) {
        *queue |= (u16)(1 << thread->unk6c);
    }
    thread->unk64 = 0;
    OSi_RescheduleThread();
    OS_RestoreIrq(irq);
}
