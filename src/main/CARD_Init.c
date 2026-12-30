#include "game/card_service.h"

extern unsigned int data_021b55c0;
extern void func_02051a10(void);

void CARD_Init(void) {
    CardService *const service = &gCartridgeState;

    if (service->flags != 0) {
        return;
    }
    service->flags = 1;
    service->source = service->dest = service->remaining = 0;
    service->dma = -1;
    service->callback = 0;
    service->callbackArg = 0;
    data_021b55c0 = 0;
    func_02051a10();
    gCardRomReader.read = CARDi_ReadCard;
    CARD_InitPulledOutCallback();
}
