#include "../game/card_service.h"
#include <nitro/os_sync.h>

extern int OS_DisableIrq(void);
extern int OS_RestoreIrq(int state);

void func_02051d04(void) {
    CardService *const service = &gCartridgeState;
    void (*callback)(void *argument) = service->callback;
    void *argument = service->callbackArg;
    int saved;

    service->request->result = 0;
    saved = OS_DisableIrq();
    service->flags &= ~(CARD_FLAG_BUSY | CARD_FLAG_TASK_SET);
    OS_WakeupThread(&service->busyQueue.waiting);
    if (service->flags & 0x10) {
        OS_WakeupThreadDirect(&service->taskThread);
    }
    OS_RestoreIrq(saved);
    if (callback) {
        callback(argument);
    }
}
