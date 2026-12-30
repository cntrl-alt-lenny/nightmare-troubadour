#include "game/scene2d.h"
/* Vram_ResetObjExtPaletteBanks: C-41 MMIO bit-clear + tail-call. */
#include "game/gx_banks.h"
#include "game/vram_reset.h"

int Vram_ResetObjExtPaletteBanks(void) {
    REG_DISPCNT &= ~0x80000000u;
    return resetBankForX_(gVramBankState_ObjExtPltt);
}
