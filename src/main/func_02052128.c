#include "game/card_service.h"
#include "game/thread_state.h"
#include <nitro/os_sync.h>

extern int OS_DisableIrq(void);
extern int OS_RestoreIrq(int state);
extern void func_02051c64(void (*task)(CardService *service));
extern void func_020522b4(CardService *service);

int func_02052128(unsigned int source, void *dest, unsigned int length,
    void (*callback)(void *argument), void *argument, int async) {
    CardService *const service = &gCartridgeState;
    int saved = OS_DisableIrq();

    while (service->flags & CARD_FLAG_BUSY) {
        OS_SleepThread(&service->busyQueue.waiting);
    }
    service->flags |= CARD_FLAG_BUSY;
    OS_RestoreIrq(saved);
    service->source = source;
    service->dest = (unsigned int)dest;
    service->remaining = length;
    service->callback = callback;
    service->callbackArg = argument;
    if (async) {
        func_02051c64(func_020522b4);
        return 1;
    }
    gCartridgeState.requestThread = gOsThreadInfo.current;
    func_020522b4(service);
    return service->request->result == 0 ? 1 : 0;
}
