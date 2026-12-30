#include "../game/card_service.h"

extern void func_02051cc4(void);

void func_020518d0(CardService *unusedService) {
    CardRomReader *request = &gCardRomReader;

    if (CARDi_ReadFromCache(request)) {
        request->read(request);
    }
    func_02051cc4();
}
