#include "../game/background_load.h"
#include <nitro/mi.h>
#include "../game/ov015_shared.h"
#include "../game/scene2d.h"
#include "game/animation_bank.h"

extern CellBank *data_ov015_022805f8;
extern CellAnimation *data_ov015_022805fc;
extern void *data_ov015_02280610;
extern const SpriteFiles data_ov015_0227ebdc;
extern const char data_ov015_0227edb4[];

extern void func_0201b930(AnimationBank **animations, CellBank **cells, CellAnimation **sprites,
    int pictureOffset, int paletteOffset, int engine, const char *const *paths, int extended,
    int paletteSize, void **loaded);
extern void *func_02006c8c(const char *path, int mode);

void func_ov015_0227afcc(int value) {
    SpriteFiles files;
    GraphicsLoadRequest load;

    MI_CpuClear32(&data_ov015_022805f4, sizeof(data_ov015_022805f4));
    files = data_ov015_0227ebdc;
    func_0201b930(&data_ov015_022805f4.animations, &data_ov015_022805f8, &data_ov015_022805fc, 0x80, 0, 2, files.paths, 1, 0x200, &data_ov015_02280610);
    func_0201b900(&load);
    load.file = func_02006c8c(data_ov015_0227edb4, 4);
    load.layer = 9;
    load.paletteOffset = 0x20;
    load.useExtendedPalette = 0;
    GraphicsLoad_Run(&load);
    CellAnimation_SetFrame(data_ov015_022805f4.unk8, (value >> 8) / 64 * 5);
    data_ov015_022805f4.unk68_19 = 0x40;
    data_ov015_022805f4.unk60_8 = 7;
    data_ov015_022805f4.unk6C = 0xff;
}
