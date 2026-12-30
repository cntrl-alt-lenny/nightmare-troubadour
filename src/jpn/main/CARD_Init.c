#include "../game/card_service.h"

extern unsigned int data_021b3420;
extern void func_02050d44(void);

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
    data_021b3420 = 0;
    func_02050d44();
    gCardRomReader.read = CARDi_ReadCard;
    CARD_InitPulledOutCallback();
}
