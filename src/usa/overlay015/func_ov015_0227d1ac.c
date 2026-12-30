#include "../game/background_load.h"
#include <nitro/mi.h>
#include "../game/ov015_shared.h"
#include "../game/scene2d.h"
#include "game/animation_bank.h"

extern CellBank *data_ov015_02282838;
extern CellAnimation *data_ov015_0228283c;
extern void *data_ov015_02282850;
extern const SpriteFiles data_ov015_02280e1c;
extern const char data_ov015_02280ff4[];

extern void func_0201b978(AnimationBank **animations, CellBank **cells, CellAnimation **sprites,
    int pictureOffset, int paletteOffset, int engine, const char *const *paths, int extended,
    int paletteSize, void **loaded);
extern void *func_02006cbc(const char *path, int mode);

void func_ov015_0227d1ac(int value) {
    SpriteFiles files;
    GraphicsLoadRequest load;

    MI_CpuClear32(&data_ov015_02282834, sizeof(data_ov015_02282834));
    files = data_ov015_02280e1c;
    func_0201b978(&data_ov015_02282834.animations, &data_ov015_02282838, &data_ov015_0228283c, 0x80, 0, 2, files.paths, 1, 0x200, &data_ov015_02282850);
    func_0201b948(&load);
    load.file = func_02006cbc(data_ov015_02280ff4, 4);
    load.layer = 9;
    load.paletteOffset = 0x20;
    load.useExtendedPalette = 0;
    GraphicsLoad_Run(&load);
    CellAnimation_SetFrame(data_ov015_02282834.unk8, (value >> 8) / 64 * 5);
    data_ov015_02282834.unk68_19 = 0x40;
    data_ov015_02282834.unk60_8 = 7;
    data_ov015_02282834.unk6C = 0xff;
}
