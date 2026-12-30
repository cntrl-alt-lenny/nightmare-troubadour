#include "game/background_load.h"
#include "game/ov000_shared.h"

typedef struct {
    const char *paths[6];
} WipeFiles;

extern const WipeFiles data_ov000_02257fe4;
extern void func_ov000_021b7c9c(int screen, int first, int second);
extern void *func_02006d98(const char *path, int mode);
extern void Ov000_ShowPlanes(int screen, int planes);

void func_ov000_021bfc6c(int pattern, int uncovers) {
    GraphicsLoadRequest load;
    WipeFiles files = data_ov000_02257fe4;

    data_ov000_0225cf5c.unk130_16 = 0;
    data_ov000_0225cf3c.wipeUncovers = uncovers;
    data_ov000_0225cf3c.wipePattern = pattern;
    REG_DB_BG2CNT = (REG_DB_BG2CNT & 0x43) | 0x408;
    func_ov000_021b7c9c(1, 4, 0);
    func_0201bafc(&load);
    load.file = func_02006d98(files.paths[data_ov000_0225cf3c.wipePattern], 4);
    load.layer = 7;
    load.x = 0;
    load.y = 0;
    load.map = -1;
    load.tileOffset = 0;
    load.paletteOffset = 0xe0;
    load.useExtendedPalette = 0;
    GraphicsLoad_Run(&load);
    Ov000_ShowPlanes(1, 4);
    data_ov000_0225cf3c.wipeTime = 255;
    REG_DB_BG2OFS = 0;
}
