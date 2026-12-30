#include "../game/background_load.h"

extern void *func_02026f98(int id);
extern void func_02006c64(void *arg0);

int func_ov020_02257000(void *cache, int tileSlot, int cardId) {
    GraphicsLoadRequest load;
    int tileOffset = (tileSlot << 10) + 0x10000;
    void *file = func_02026f98(cardId);

    func_0201b900(&load);
    load.layer = 9;
    load.file = file;
    load.tileOffset = tileOffset;
    load.useExtendedPalette = 1;
    load.paletteOffset = (cardId != 0) ? -1 : 0;
    GraphicsLoad_Run(&load);
    func_02006c64(file);
    return tileOffset;
}
