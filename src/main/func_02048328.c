#include <nitro/os_sync.h>

void func_02048328(void *thread) {
    OS_WakeupThreadDirect(thread);
}
