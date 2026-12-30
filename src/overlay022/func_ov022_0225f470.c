#include "game/scene2d.h"
#include "game/animation_bank.h"
#include "game/ov022_shared.h"

typedef struct {
    char *names[4];
} Names;

extern Names data_ov022_02267adc;
extern const char data_ov022_02267b40[];

extern int OS_SPrintf(char *dst, const char *format, ...);
/* The four paths are filled by index. Named SpriteFiles assignments change the loop. */
extern void func_0201bb2c(AnimationBank **animations, CellBank **cells, CellAnimation **sprites,
    int pictureOffset, int paletteOffset, int engine, char **files, int extended,
    int paletteSize, void **loaded);

void func_ov022_0225f470(Ov022_02267e44Part2B40 *arg0, const char *path, int engine, int arg3, int arg4) {
    char *paths[4];
    Names endings;
    char buffers[4][32];
    int i;
    char *buffer;
    int vram;

    func_ov022_0225f554(arg0);
    endings = data_ov022_02267adc;
    buffer = buffers[0];
    for (i = 0; i < 4; i++) {
        OS_SPrintf(buffer, data_ov022_02267b40, path, endings.names[i]);
        paths[i] = buffer;
        buffer += 32;
    }
    vram = engine == 1 ? 1 : 2;
    func_0201bb2c(&arg0->unk8, &arg0->unkc, arg0->unk10, arg3, arg4 << 9, vram, paths,
                  arg4 > 0 ? 1 : 0, 0x200, &arg0->unk90);
    arg0->unk4 = arg3;
    arg0->unk0 = arg4;
}
