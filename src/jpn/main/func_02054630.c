#include "../game/cartridge_slot.h"

unsigned int func_02054630(void) {
    unsigned int result = 0;
    if (Cartridge_GetNonOptionBit()) {
        CartridgeInfo *info = CARTRIDGE_INFO;
        result = info->gameCode;
    }
    return result;
}
