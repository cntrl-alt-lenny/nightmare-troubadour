#include "../game/display_tables.h"
#include "../game/texture_load.h"

extern const TextureBankLoad data_0206692e[];
extern const TextureBankLoad data_02066930[];
extern int Vram_ResetTextureBanks(void);

void GX_BeginLoadTex(void) {
    int banks = Vram_ResetTextureBanks();
    int firstAddr = gGxTextureBankLoadTable[banks].firstAddr;
    int secondAddr = data_0206692e[banks].firstAddr;
    int firstBlockSize = data_02066930[banks].firstAddr;

    gGxLoadTexBanks = banks;
    gGxLoadTexFirstAddr = firstAddr << 12;
    gGxLoadTexSecondAddress = secondAddr << 12;
    gGxTexFirstBlockSize = firstBlockSize << 12;
}
