#include "../game/vram_banks.h"

u32 func_02042b78(void) {
    return disableBankForX_(gVramBankState);
}
