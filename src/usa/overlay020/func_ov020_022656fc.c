#include "../game/scene2d.h"
#include "../game/background_load.h"

extern struct SoundEntry *func_0202d568(int sound, int slot, int value, int flags);

typedef struct {
    char pad0[0x5c8];
    int linkCount;
    int linkTimer;
} Ov020BoardMarkers;

extern const char data_ov020_0227cb5c[];
extern void *func_02006cbc(const char *path, int mode);
extern void func_02006c94(void *arg0);

void func_ov020_022656fc(Ov020BoardMarkers *board, int linkNumber) {
    GraphicsLoadRequest load;
    void *file;

    if (linkNumber != board->linkCount) {
        return;
    }
    board->linkCount--;
    board->linkTimer = -16;
    file = func_02006cbc(data_ov020_0227cb5c, 4);
    func_0201b948(&load);
    load.layer = 9;
    load.file = file;
    load.tileOffset = 0x8f00;
    load.paletteOffset = -1;
    GraphicsLoad_Run(&load);
    func_02006c94(file);
    func_0202d568(0x36, -1, 0, 1);
}
