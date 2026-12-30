#include "game/vram_banks.h"

u32 func_02043820(void) {
    return disableBankForX_(gVramBankState);
}
