#include <nitro/io.h>
#include "../game/scene.h"
#include <nitro/os_irq.h>

void Main_SetTransferPoll(SceneStep poll) {
    volatile unsigned int *interruptEnable = &REG_IE;

    OS_SetIrqMask(*interruptEnable & ~1u);
    gSharedState.poll = poll;
    OS_SetIrqMask(*interruptEnable | 1u);
}
