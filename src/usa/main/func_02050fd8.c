#include "../game/card_service.h"
#include "../game/thread_state.h"
#include <nitro/os_sync.h>

extern unsigned int func_0204773c(OSThread *thread);

void func_02050fd8(void (*task)(CardService *service)) {
    CardService *const service = &gCartridgeState;
    unsigned int priority = service->taskPriority;

    switch (priority) {
    case 0x20:
        priority = func_0204773c(gOsThreadInfo.current);
        if (priority != 0) {
            priority--;
        }
        break;
    case 0x21:
        priority = func_0204773c(gOsThreadInfo.current);
        if (priority < 0x1f) {
            priority++;
        }
        break;
    }
    OS_SetThreadPriority(&service->taskThread, priority);
    service->requestThread = &service->taskThread;
    service->task = task;
    service->flags |= CARD_FLAG_TASK_SET;
    OS_WakeupThreadDirect(&service->taskThread);
}
