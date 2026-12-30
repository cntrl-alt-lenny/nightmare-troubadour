typedef struct {
    char pad0[0x28];
    void (*callback)(void *argument);
    void *callbackArg;
    char pad30[4];
    unsigned int flags;
    char pad38[4];
    char taskThread[0x94];
    void *requestThread;
    void *busyQueue[2];
} CardService;

extern int OS_DisableIrq(void);
extern int OS_RestoreIrq(int state);
extern void OS_WakeupThreadDirect(void *thread);
extern void OS_WakeupThread(void *queue);

void func_02052370(CardService *service) {
    void (*callback)(void *argument) = service->callback;
    void *argument = service->callbackArg;
    int saved = OS_DisableIrq();

    service->flags &= ~0xc;
    OS_WakeupThread(&service->busyQueue);
    if (service->flags & 0x10) {
        OS_WakeupThreadDirect(&service->taskThread);
    }
    OS_RestoreIrq(saved);
    if (callback) {
        callback(argument);
    }
}
