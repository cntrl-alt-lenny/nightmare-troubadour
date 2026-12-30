typedef struct GraphicsLoadRequest {
    void *file;
    int unk4;
    int map;
    int tileOffset;
    short paletteOffset;
    unsigned short spriteCount;
    unsigned short layer : 4;
    unsigned short unk14_4 : 1;
    unsigned short unk14_5 : 11;
    unsigned short unk16;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
} GraphicsLoadRequest;

extern void *Card_LoadSmallPicture(int id);
extern int func_0201bafc(GraphicsLoadRequest *load);
extern int GraphicsLoad_Run(GraphicsLoadRequest *load);
extern void func_02006d70(void *arg0);

int func_ov020_02259454(void *cache, int tileSlot, int cardId) {
    GraphicsLoadRequest load;
    int tileOffset = (tileSlot << 10) + 0x10000;
    void *file = Card_LoadSmallPicture(cardId);

    func_0201bafc(&load);
    load.layer = 9;
    load.file = file;
    load.tileOffset = tileOffset;
    load.unk14_4 = 1;
    load.paletteOffset = (cardId != 0) ? -1 : 0;
    GraphicsLoad_Run(&load);
    func_02006d70(file);
    return tileOffset;
}
