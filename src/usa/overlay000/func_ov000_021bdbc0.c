#include "../game/background_load.h"
#include "../game/ov000_shared.h"
#include "../game/ov000_story.h"

extern const WipeFiles data_ov000_02254ba4;
extern void func_ov000_021b5bf0(int screen, int first, int second);
extern void *func_02006cbc(const char *path, int mode);
extern void Ov000_ShowPlanes(int screen, int planes);

void func_ov000_021bdbc0(int pattern, int uncovers) {
    GraphicsLoadRequest load;
    WipeFiles files = data_ov000_02254ba4;

    data_ov000_02273fbc.unk130_16 = 0;
    data_ov000_02273f9c.wipeUncovers = uncovers;
    data_ov000_02273f9c.wipePattern = pattern;
    REG_DB_BG2CNT = (REG_DB_BG2CNT & 0x43) | 0x408;
    func_ov000_021b5bf0(1, 4, 0);
    func_0201b948(&load);
    load.file = func_02006cbc(files.paths[data_ov000_02273f9c.wipePattern], 4);
    load.layer = 7;
    load.x = 0;
    load.y = 0;
    load.map = -1;
    load.tileOffset = 0;
    load.paletteOffset = 0xe0;
    load.useExtendedPalette = 0;
    GraphicsLoad_Run(&load);
    Ov000_ShowPlanes(1, 4);
    data_ov000_02273f9c.wipeTime = 255;
    REG_DB_BG2OFS = 0;
}
