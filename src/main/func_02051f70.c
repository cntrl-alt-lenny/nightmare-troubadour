typedef unsigned short u16;

typedef struct {
    int result;
    char pad4[8];
    void *source;
    void *dest;
    unsigned int size;
} CardRequest;

typedef struct {
    CardRequest *request;
    char pad4[0x24];
    void (*callback)(void *argument);
    void *callbackArg;
    char pad30[4];
    unsigned int flags;
    char pad38[4];
    char taskThread[0x94];
    void *requestThread;
    u16 busyQueue;
    char padd6[0xa];
    unsigned char buffer[0x20];
} CardService;

typedef struct {
    char pad0[8];
    void *current;
} ThreadInfo;

extern CardService gCartridgeState;
extern ThreadInfo gOsThreadInfo;

extern void CARD_CheckEnabled(void);
extern int OS_DisableIrq(void);
extern int OS_RestoreIrq(int state);
extern void OS_SleepThread(u16 *queue);
extern void func_02051d98(int type);
extern int func_02052aa8(CardService *service, int command, int retries);
extern void func_02052370(CardService *service);

int func_02051f70(int type) {
    CardService *const service = &gCartridgeState;
    int irq;

    CARD_CheckEnabled();
    irq = OS_DisableIrq();
    while (service->flags & 4) {
        OS_SleepThread(&service->busyQueue);
    }
    service->flags |= 4;
    OS_RestoreIrq(irq);
    func_02051d98(type);
    service->callback = 0;
    service->callbackArg = 0;
    gCartridgeState.requestThread = gOsThreadInfo.current;
    func_02052aa8(service, 2, 1);
    service->request->source = 0;
    service->request->dest = service->buffer;
    service->request->size = 1;
    func_02052aa8(service, 6, 1);
    func_02052370(service);
    return service->request->result == 0;
}
