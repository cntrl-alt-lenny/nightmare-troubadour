#include "../game/vram_banks.h"

u32 func_02042bb8(void) {
    return disableBankForX_(gVramBankState);
}
