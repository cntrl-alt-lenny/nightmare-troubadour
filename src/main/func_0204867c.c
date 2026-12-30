typedef unsigned short u16;

typedef struct OSThread {
    char pad0[0x64];
    int unk64;
    struct OSThread *unk68;
    int unk6c;
    char pad70[0x20];
    u16 unk90;
} OSThread;

extern OSThread **data_021b2dcc;
extern OSThread *data_021b2dec[16];
extern int OS_DisableIrq(void);
extern void func_02048f54(OSThread *thread);
extern void func_02048960(OSThread *thread);
extern void func_020485a0(u16 *queue);
extern void OSi_RescheduleThread(void);
extern void OS_HaltForever(void);

void func_0204867c(void) {
    OSThread *thread;

    OS_DisableIrq();
    thread = *data_021b2dcc;
    func_02048f54(thread);
    func_02048960(thread);
    data_021b2dec[thread->unk6c] = 0;
    thread->unk64 = 2;
    func_020485a0(&thread->unk90);
    OSi_RescheduleThread();
    OS_HaltForever();
}
