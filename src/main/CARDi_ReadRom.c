typedef unsigned short u16;

typedef struct {
    char pad0[0x18];
    unsigned int source;
    void *dest;
    unsigned int remaining;
    unsigned int dma;
    void (*callback)(void *argument);
    void *callbackArg;
    char pad30[4];
    unsigned int flags;
    char pad38[0x98];
    void *requestThread;
    u16 busyQueue[4];
} CardService;

typedef struct CardRomReader {
    void (*read)(struct CardRomReader *request);
    unsigned int ctrl;
} CardRomReader;

typedef struct {
    char pad0[8];
    void *current;
} ThreadInfo;

extern CardService gCartridgeState;
extern CardRomReader gCardRomReader;
extern unsigned int data_021b55c0;
extern ThreadInfo gOsThreadInfo;
extern void CARD_CheckEnabled(void);
extern int OS_DisableIrq(void);
extern int OS_RestoreIrq(int state);
extern void OS_SleepThread(u16 *queue);
extern void MI_StopDma(int channel);
extern int func_020526d0(CardRomReader *request);
extern int func_02052468(void);
extern void func_02051c64(void (*task)(CardService *service));
extern void func_0205259c(CardService *service);

void CARDi_ReadRom(unsigned int dma, unsigned int source, void *dest, unsigned int length,
    void (*callback)(void *argument), void *argument, int async) {
    CardService *const service = &gCartridgeState;
    CardRomReader *request = &gCardRomReader;
    int saved;

    CARD_CheckEnabled();
    saved = OS_DisableIrq();
    while (service->flags & 4) {
        OS_SleepThread(service->busyQueue);
    }
    service->flags |= 4;
    OS_RestoreIrq(saved);
    service->dma = dma;
    service->source = source + data_021b55c0;
    service->dest = dest;
    service->remaining = length;
    service->callback = callback;
    service->callbackArg = argument;
    if (dma <= 3) {
        MI_StopDma(dma);
    }
    if (func_020526d0(request)) {
        if (!async) {
            func_02052468();
        }
    } else if (async) {
        func_02051c64(func_0205259c);
    } else {
        service->requestThread = gOsThreadInfo.current;
        func_0205259c(service);
    }
}
