#include <nitro/os_format.h>
#include "game/ov000_shared.h"
#include "game/scene2d.h"
#include "game/animation_bank.h"

typedef struct {
    const char *unk0[4];
} Unk_0225a494;

extern const Unk_0225a494 data_ov000_0225a494;
extern const char data_ov000_0225a690[];

/* The four paths are filled by index. Named SpriteFiles assignments change the loop. */
extern void func_0201bb2c(AnimationBank **animations, CellBank **cells, CellAnimation **sprites,
    int pictureOffset, int paletteOffset, int engine, char **files, int extended,
    int paletteSize, void **loaded);

void func_ov000_021c7a9c(Ov000_021c7b80 *arg0, const char *arg1, int arg2, int arg3, int arg4) {
    char names[4][0x20];
    char *files[4];
    Unk_0225a494 suffixes;
    int mode;
    int i;

    func_ov000_021c7b80(arg0);
    suffixes = data_ov000_0225a494;
    for (i = 0; i < 4; i++) {
        OS_SPrintf(names[i], data_ov000_0225a690, arg1, suffixes.unk0[i]);
        files[i] = names[i];
    }
    mode = arg2 == 1 ? 1 : 2;
    func_0201bb2c(&arg0->unk8, &arg0->unkc, arg0->unk10, arg3, arg4 << 9, mode, files, arg4 > 0 ? 1 : 0, 0x200, &arg0->unk90);
    arg0->unk4 = arg3;
    arg0->unk0 = arg4;
}
