#include "game/scene.h"
#include <nitro/os_irq.h>

void Main_SetTransferPoll(SceneStep poll) {
    volatile unsigned int *interruptEnable = (volatile unsigned int *)0x04000210;

    OS_SetIrqMask(*interruptEnable & ~1u);
    gSharedState.poll = poll;
    OS_SetIrqMask(*interruptEnable | 1u);
}
