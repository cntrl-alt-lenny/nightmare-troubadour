#include "../game/pxi_callbacks.h"
#include "../game/sound_commands.h"
#include <nitro/os_irq.h>

void PxiFifoCallback(int slot, void *payload, int error) {
    unsigned int data = (unsigned int)payload;
    int saved = OS_DisableIrq();
    SNDi_CallAlarmHandler(data);
    OS_RestoreIrq(saved);
}
