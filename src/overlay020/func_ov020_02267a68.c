#include "game/background_load.h"

typedef unsigned int u32;

typedef struct {
    char pad0[0x5c8];
    int linkCount;
    int linkTimer;
} Ov020BoardMarkers;

typedef struct SoundEntry SoundEntry;

extern const char data_ov020_0227ef0c[];
extern void *func_02006d98(const char *path, int mode);
extern void func_02006d70(void *arg0);
extern SoundEntry *Sound_PlayEffect(u32 id, int slot, int value, int flags);

void func_ov020_02267a68(Ov020BoardMarkers *board, int linkNumber) {
    GraphicsLoadRequest load;
    void *file;

    if (linkNumber != board->linkCount) {
        return;
    }
    board->linkCount--;
    board->linkTimer = -16;
    file = func_02006d98(data_ov020_0227ef0c, 4);
    func_0201bafc(&load);
    load.layer = 9;
    load.file = file;
    load.tileOffset = 0x8f00;
    load.paletteOffset = -1;
    GraphicsLoad_Run(&load);
    func_02006d70(file);
    Sound_PlayEffect(0x36, -1, 0, 1);
}
