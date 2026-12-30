#include "../game/irq_callback.h"
#include "../game/shared_scene.h"

typedef struct Dtcm {
    char pad0[0x3ff8];
    u32 unk3ff8;
} Dtcm;

extern void *data_02092598;

extern void OS_WakeupThreadDirect(void *thread);

void func_02006958(void) {
    gSharedState.interruptFlags |= 1;
    gSharedState.vblanks++;
    ((Dtcm *)data_027e0000)->unk3ff8 |= 1;
    if (gSharedState.soundCallback != 0) {
        gSharedState.soundCallback();
    }
    if (gSharedState.wirelessCallback != 0) {
        gSharedState.wirelessCallback();
    }
    if (gSharedState.vblank != 0) {
        gSharedState.vblank();
    }
    OS_WakeupThreadDirect(data_02092598);
}
