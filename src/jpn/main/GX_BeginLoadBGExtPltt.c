#include <nitro/io.h>
#include "../game/gx_banks.h"
#include "../game/display_load.h"
#include "../game/vram_reset.h"

void GX_BeginLoadBGExtPltt(void) {
    int r = Vram_ResetBgExtPaletteBanks();
    gGX_LoadBgExtPlttBank = r;
    switch (r) {
    case 0:
        return;
    case 0x10:
        gGxBgExtPlttLoadAddress = VRAM_E;
        gGxBgExtPlttStartOffset = 0;
        return;
    case 0x40:
        gGxBgExtPlttLoadAddress = VRAM_G;
        gGxBgExtPlttStartOffset = 0x4000;
        return;
    case 0x20:
    case 0x60:
        gGxBgExtPlttLoadAddress = VRAM_F;
        gGxBgExtPlttStartOffset = 0;
        return;
    }
}
