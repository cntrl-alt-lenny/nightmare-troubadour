#include <nitro/os_format.h>
#include "../game/ov021_shared.h"
#include "../game/scene2d.h"
#include "game/animation_bank.h"

typedef struct {
    int unk0[4];
} Unk_ov021_02262108;

extern const Unk_ov021_02262108 data_ov021_02276f48;
extern const char data_ov021_022770f0[];
extern void func_0201b930(AnimationBank **animations, CellBank **cells, CellAnimation **sprites,
    int pictureOffset, int paletteOffset, int engine, const char *const *paths, int extended,
    int paletteSize, void **loaded);

void func_ov021_02276d7c(Ov021_02262028 *arg0, const char *name, int arg2, int arg3, int arg4) {
    char names[4][0x20];
    char *files[4];
    Unk_ov021_02262108 ids;
    int size;
    int scale;
    int i;

    func_ov021_02276e64(arg0);
    ids = data_ov021_02276f48;
    for (i = 0; i < 4; i++) {
        OS_SPrintf(names[i], data_ov021_022770f0, name, ids.unk0[i]);
        files[i] = names[i];
    }
    size = arg4 < 0 ? 0x20 : 0x200;
    scale = arg4 < 0 ? -arg4 << 5 : arg4 << 9;
    func_0201b930(&arg0->unk8, &arg0->unkc, arg0->unk10, arg3, scale, arg2, (const char *const *)files, arg4 < 0 ? 0 : 1, size, &arg0->unk18);
    arg0->unk4 = arg3;
    arg0->unk0 = arg4;
}
