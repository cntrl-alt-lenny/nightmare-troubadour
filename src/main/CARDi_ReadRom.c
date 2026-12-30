#include "game/card_service.h"
#include "game/thread_state.h"
#include <nitro/os_sync.h>

extern unsigned int data_021b55c0;
extern int OS_DisableIrq(void);
extern int OS_RestoreIrq(int state);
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
    while (service->flags & CARD_FLAG_BUSY) {
        OS_SleepThread(&service->busyQueue.waiting);
    }
    service->flags |= CARD_FLAG_BUSY;
    OS_RestoreIrq(saved);
    service->dma = dma;
    service->source = source + data_021b55c0;
    service->dest = (unsigned int)dest;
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
