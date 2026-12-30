#include "../game/card_service.h"
#include <nitro/os_sync.h>

extern int OS_DisableIrq(void);
extern int OS_RestoreIrq(int state);

void func_02051068(void) {
    CardService *service = &gCartridgeState;

    for (;;) {
        int saved = OS_DisableIrq();

        for (;;) {
            if (service->flags & CARD_FLAG_TASK_SET) {
                break;
            }
            service->requestThread = &service->taskThread;
            OS_SleepThread(0);
        }
        OS_RestoreIrq(saved);
        service->task(service);
    }
}
