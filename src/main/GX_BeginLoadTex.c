typedef unsigned short u16;

typedef struct {
    u16 unk0;
    u16 pad2[2];
} TextureBankField;

extern const TextureBankField gGxTextureBankLoadTable[];
extern const TextureBankField data_020675a6[];
extern const TextureBankField data_020675a8[];
extern int gGxLoadTexBanks;
extern int gGxLoadTexFirstAddr;
extern int gGxLoadTexSecondAddress;
extern int gGxTexFirstBlockSize;
extern int Vram_ResetTextureBanks(void);

void GX_BeginLoadTex(void) {
    int banks = Vram_ResetTextureBanks();
    int firstAddr = gGxTextureBankLoadTable[banks].unk0;
    int secondAddr = data_020675a6[banks].unk0;
    int firstBlockSize = data_020675a8[banks].unk0;

    gGxLoadTexBanks = banks;
    gGxLoadTexFirstAddr = firstAddr << 12;
    gGxLoadTexSecondAddress = secondAddr << 12;
    gGxTexFirstBlockSize = firstBlockSize << 12;
}
