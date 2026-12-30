#include "game/display_tables.h"
#include "game/texture_load.h"

extern const TextureBankLoad data_020675a6[];
extern const TextureBankLoad data_020675a8[];
extern int Vram_ResetTextureBanks(void);

void GX_BeginLoadTex(void) {
    int banks = Vram_ResetTextureBanks();
    int firstAddr = gGxTextureBankLoadTable[banks].firstAddr;
    int secondAddr = data_020675a6[banks].firstAddr;
    int firstBlockSize = data_020675a8[banks].firstAddr;

    gGxLoadTexBanks = banks;
    gGxLoadTexFirstAddr = firstAddr << 12;
    gGxLoadTexSecondAddress = secondAddr << 12;
    gGxTexFirstBlockSize = firstBlockSize << 12;
}
