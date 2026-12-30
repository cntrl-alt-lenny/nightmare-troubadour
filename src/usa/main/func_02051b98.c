#include "../game/card_service.h"

extern void MI_StopDma(int channel);
extern unsigned int OS_DisableIrqMask(unsigned int mask);
extern unsigned int OS_ResetRequestIrqMask(unsigned int value);
extern void func_02051d04(void);

void func_02051b98(void) {
    MI_StopDma(gCartridgeState.dma);
    gCartridgeState.source += 0x200;
    gCartridgeState.dest += 0x200;
    gCartridgeState.remaining -= 0x200;
    if (gCartridgeState.remaining == 0) {
        OS_DisableIrqMask(0x80000);
        OS_ResetRequestIrqMask(0x80000);
        func_02051d04();
    } else {
        CARDi_SetCardDma();
    }
}
