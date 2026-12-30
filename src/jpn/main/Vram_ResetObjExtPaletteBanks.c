#include "../game/scene2d.h"
#include "../game/gx_banks.h"
#include "../game/vram_reset.h"

int Vram_ResetObjExtPaletteBanks(void) {
    REG_DISPCNT &= ~0x80000000u;
    return resetBankForX_(gVramBankState_ObjExtPltt);
}
