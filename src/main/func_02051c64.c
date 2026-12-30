typedef struct {
    char pad0[0x70];
    char *unk70;
} Unk020059a4;

typedef struct {
    char pad0[8];
    Unk020059a4 *current;
} ThreadInfo;

typedef struct CardService {
    void *request;
    char pad4[0x24];
    void (*callback)(void *argument);
    void *callbackArg;
    void (*task)(struct CardService *service);
    unsigned int flags;
    unsigned int taskPriority;
    char taskThread[0x94];
    void *requestThread;
} CardService;

extern CardService gCartridgeState;
extern ThreadInfo gOsThreadInfo;

extern char *func_020483a4(Unk020059a4 *self);
extern int OS_SetThreadPriority(void *thread, unsigned int priority);
extern void OS_WakeupThreadDirect(void *thread);

void func_02051c64(void (*task)(CardService *service)) {
    CardService *const service = &gCartridgeState;
    unsigned int priority = service->taskPriority;

    switch (priority) {
    case 0x20:
        priority = (unsigned int)func_020483a4(gOsThreadInfo.current);
        if (priority != 0) {
            priority--;
        }
        break;
    case 0x21:
        priority = (unsigned int)func_020483a4(gOsThreadInfo.current);
        if (priority < 0x1f) {
            priority++;
        }
        break;
    }
    OS_SetThreadPriority(service->taskThread, priority);
    service->requestThread = service->taskThread;
    service->task = task;
    service->flags |= 8;
    OS_WakeupThreadDirect(service->taskThread);
}
