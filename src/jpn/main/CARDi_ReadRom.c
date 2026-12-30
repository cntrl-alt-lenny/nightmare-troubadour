#include "../game/card_service.h"
#include "../game/thread_state.h"
#include <nitro/os_sync.h>

extern unsigned int data_021b3420;
extern int OS_DisableIrq(void);
extern int OS_RestoreIrq(int state);
extern void MI_StopDma(int channel);
extern int func_02051a04(CardRomReader *request);
extern int func_0205179c(void);
extern void func_02050f98(void (*task)(CardService *service));
extern void func_020518d0(CardService *service);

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
    service->source = source + data_021b3420;
    service->dest = (unsigned int)dest;
    service->remaining = length;
    service->callback = callback;
    service->callbackArg = argument;
    if (dma <= 3) {
        MI_StopDma(dma);
    }
    if (func_02051a04(request)) {
        if (!async) {
            func_0205179c();
        }
    } else if (async) {
        func_02050f98(func_020518d0);
    } else {
        service->requestThread = gOsThreadInfo.current;
        func_020518d0(service);
    }
}
