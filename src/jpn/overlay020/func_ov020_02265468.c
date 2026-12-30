#include "../game/scene2d.h"
#include "../game/background_load.h"

extern struct SoundEntry *func_0202d528(int sound, int slot, int value, int flags);

typedef struct {
    char pad0[0x5c8];
    int linkCount;
    int linkTimer;
} Ov020BoardMarkers;

extern const char data_ov020_0227c8bc[];
extern void *func_02006c8c(const char *path, int mode);
extern void func_02006c64(void *arg0);

void func_ov020_02265468(Ov020BoardMarkers *board, int linkNumber) {
    GraphicsLoadRequest load;
    void *file;

    if (linkNumber != board->linkCount) {
        return;
    }
    board->linkCount--;
    board->linkTimer = -16;
    file = func_02006c8c(data_ov020_0227c8bc, 4);
    func_0201b900(&load);
    load.layer = 9;
    load.file = file;
    load.tileOffset = 0x8f00;
    load.paletteOffset = -1;
    GraphicsLoad_Run(&load);
    func_02006c64(file);
    func_0202d528(0x36, -1, 0, 1);
}
