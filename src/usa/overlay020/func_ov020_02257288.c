#include "../game/background_load.h"

extern void *func_02026fe0(int id);
extern void func_02006c94(void *arg0);

int func_ov020_02257288(void *cache, int tileSlot, int cardId) {
    GraphicsLoadRequest load;
    int tileOffset = (tileSlot << 10) + 0x10000;
    void *file = func_02026fe0(cardId);

    func_0201b948(&load);
    load.layer = 9;
    load.file = file;
    load.tileOffset = tileOffset;
    load.useExtendedPalette = 1;
    load.paletteOffset = (cardId != 0) ? -1 : 0;
    GraphicsLoad_Run(&load);
    func_02006c94(file);
    return tileOffset;
}
