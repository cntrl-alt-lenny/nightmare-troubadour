#include "../game/card_service.h"

extern void func_02051d04(void);

void func_02051910(CardService *unusedService) {
    CardRomReader *request = &gCardRomReader;

    if (CARDi_ReadFromCache(request)) {
        request->read(request);
    }
    func_02051d04();
}
