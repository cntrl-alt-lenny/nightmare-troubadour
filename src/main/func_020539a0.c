typedef void (*WmCallback)(void *event);

typedef struct WmSystemWork {
    char pad0[0xc0];
    WmCallback unkC0[16];
    int unk100[16];
} WmSystemWork;

extern int OS_DisableIrq(void);
extern int OS_RestoreIrq(int state);
extern int WMi_CheckInitialized(void);
extern void *WMi_GetSystemWork(void);

int func_020539a0(int port, WmCallback callback, int arg) {
    int irq = OS_DisableIrq();
    int result = WMi_CheckInitialized();
    WmSystemWork *work;

    if (result != 0) {
        OS_RestoreIrq(irq);
        return result;
    }
    work = WMi_GetSystemWork();
    work->unkC0[port] = callback;
    work->unk100[port] = arg;
    OS_RestoreIrq(irq);
    return 0;
}
