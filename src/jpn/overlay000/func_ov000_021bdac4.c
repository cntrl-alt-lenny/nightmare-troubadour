#include "../game/background_load.h"
#include "../game/ov000_shared.h"
#include "../game/ov000_story.h"

extern const WipeFiles data_ov000_02254aa4;
extern void func_ov000_021b5af0(int screen, int first, int second);
extern void *func_02006c8c(const char *path, int mode);
extern void Ov000_ShowPlanes(int screen, int planes);

void func_ov000_021bdac4(int pattern, int uncovers) {
    GraphicsLoadRequest load;
    WipeFiles files = data_ov000_02254aa4;

    data_ov000_02271ddc.unk130_16 = 0;
    data_ov000_02271dbc.wipeUncovers = uncovers;
    data_ov000_02271dbc.wipePattern = pattern;
    REG_DB_BG2CNT = (REG_DB_BG2CNT & 0x43) | 0x408;
    func_ov000_021b5af0(1, 4, 0);
    func_0201b900(&load);
    load.file = func_02006c8c(files.paths[data_ov000_02271dbc.wipePattern], 4);
    load.layer = 7;
    load.x = 0;
    load.y = 0;
    load.map = -1;
    load.tileOffset = 0;
    load.paletteOffset = 0xe0;
    load.useExtendedPalette = 0;
    GraphicsLoad_Run(&load);
    Ov000_ShowPlanes(1, 4);
    data_ov000_02271dbc.wipeTime = 255;
    REG_DB_BG2OFS = 0;
}
