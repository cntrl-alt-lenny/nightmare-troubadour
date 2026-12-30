typedef void (*WmCallback)(void *event);

typedef struct WmSystemWork {
    char pad0[0xbc];
    WmCallback unkBC;
} WmSystemWork;

extern int OS_DisableIrq(void);
extern int OS_RestoreIrq(int state);
extern int WMi_CheckInitialized(void);
extern void *WMi_GetSystemWork(void);

int WM_SetIndCallback(WmCallback callback) {
    int irq = OS_DisableIrq();
    int result = WMi_CheckInitialized();
    WmSystemWork *work;

    if (result != 0) {
        OS_RestoreIrq(irq);
        return result;
    }
    work = WMi_GetSystemWork();
    work->unkBC = callback;
    OS_RestoreIrq(irq);
    return 0;
}
