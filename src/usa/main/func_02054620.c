#include "../game/cartridge_slot.h"

unsigned short func_02054620(void) {
    unsigned short result = 0;
    if (Cartridge_GetNonOptionBit()) {
        CartridgeInfo *info = CARTRIDGE_INFO;
        result = info->makerCode;
    }
    return result;
}
