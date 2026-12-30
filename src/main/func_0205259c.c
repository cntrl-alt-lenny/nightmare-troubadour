#include "game/card_service.h"

extern void func_02052990(void);

void func_0205259c(CardService *unusedService) {
    CardRomReader *request = &gCardRomReader;

    if (CARDi_ReadFromCache(request)) {
        request->read(request);
    }
    func_02052990();
}
