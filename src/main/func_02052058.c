typedef unsigned short u16;

typedef struct {
    int result;
} CardRequest;

typedef struct {
    CardRequest *request;
    char pad4[0x14];
    const void *source;
    unsigned int dest;
    unsigned int remaining;
    char pad24[4];
    void (*callback)(void *argument);
    void *callbackArg;
    char pad30[4];
    unsigned int flags;
    char pad38[0x98];
    void *requestThread;
    u16 busyQueue[4];
} CardService;

typedef struct {
    char pad0[8];
    void *unk8;
} ThreadInfo;

extern CardService gCartridgeState;
extern ThreadInfo gOsThreadInfo;
extern int OS_DisableIrq(void);
extern int OS_RestoreIrq(int state);
extern void OS_SleepThread(u16 *queue);
extern void func_02051c64(void (*task)(CardService *service));
extern void func_020521f8(CardService *service);

int func_02052058(unsigned int dest, const void *source, unsigned int length,
    void (*callback)(void *argument), void *argument, int async) {
    CardService *const service = &gCartridgeState;
    int saved = OS_DisableIrq();

    while (service->flags & 4) {
        OS_SleepThread(service->busyQueue);
    }
    service->flags |= 4;
    OS_RestoreIrq(saved);
    service->source = source;
    service->dest = dest;
    service->remaining = length;
    service->callback = callback;
    service->callbackArg = argument;
    if (async) {
        func_02051c64(func_020521f8);
        return 1;
    }
    gCartridgeState.requestThread = gOsThreadInfo.unk8;
    func_020521f8(service);
    return service->request->result == 0 ? 1 : 0;
}
