#include "game/card_service.h"
#include "game/thread_state.h"
#include <nitro/os_sync.h>

extern int OS_DisableIrq(void);
extern int OS_RestoreIrq(int state);
extern void func_02051d98(int type);
extern int func_02052aa8(CardService *service, int command, int retries);
extern void func_02052370(CardService *service);

int func_02051f70(int type) {
    CardService *const service = &gCartridgeState;
    int irq;

    CARD_CheckEnabled();
    irq = OS_DisableIrq();
    while (service->flags & CARD_FLAG_BUSY) {
        OS_SleepThread(&service->busyQueue.waiting);
    }
    service->flags |= CARD_FLAG_BUSY;
    OS_RestoreIrq(irq);
    func_02051d98(type);
    service->callback = 0;
    service->callbackArg = 0;
    gCartridgeState.requestThread = gOsThreadInfo.current;
    func_02052aa8(service, 2, 1);
    service->request->source = 0;
    service->request->dest = (unsigned int)service->buffer;
    service->request->size = 1;
    func_02052aa8(service, 6, 1);
    func_02052370(service);
    return service->request->result == 0;
}
