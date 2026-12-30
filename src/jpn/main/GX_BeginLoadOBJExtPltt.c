#include <nitro/io.h>
#include "../game/gx_banks.h"
#include "../game/vram_reset.h"

void GX_BeginLoadOBJExtPltt(void) {
    int r = Vram_ResetObjExtPaletteBanks();
    gGxObjExtPlttBank = r;
    switch (r) {
    case 0:
        return;
    case 0x40:
        gObjExtPlttAddress = VRAM_G;
        return;
    case 0x20:
        gObjExtPlttAddress = VRAM_F;
        return;
    }
}
