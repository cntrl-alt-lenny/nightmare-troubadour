#include "../game/card_service.h"
#include "../game/thread_state.h"
#include <nitro/os_sync.h>

extern int OS_DisableIrq(void);
extern int OS_RestoreIrq(int state);
extern void func_02050fd8(void (*task)(CardService *service));
extern void func_0205156c(CardService *service);

int func_020513cc(unsigned int dest, const void *source, unsigned int length,
    void (*callback)(void *argument), void *argument, int async) {
    CardService *const service = &gCartridgeState;
    int saved = OS_DisableIrq();

    while (service->flags & CARD_FLAG_BUSY) {
        OS_SleepThread(&service->busyQueue.waiting);
    }
    service->flags |= CARD_FLAG_BUSY;
    OS_RestoreIrq(saved);
    service->source = (unsigned int)source;
    service->dest = dest;
    service->remaining = length;
    service->callback = callback;
    service->callbackArg = argument;
    if (async) {
        func_02050fd8(func_0205156c);
        return 1;
    }
    gCartridgeState.requestThread = gOsThreadInfo.current;
    func_0205156c(service);
    return service->request->result == 0 ? 1 : 0;
}
