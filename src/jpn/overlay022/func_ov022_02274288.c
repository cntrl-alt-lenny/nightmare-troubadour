#include "../game/sprite_load.h"
#include "../game/ov022_shared.h"

typedef struct {
    char *names[4];
} Names;

extern Names data_ov022_0227c83c;
extern const char data_ov022_0227c8a0[];

extern int OS_SPrintf(char *dst, const char *format, ...);

void func_ov022_02274288(Ov022_02267e44Part2B40 *arg0, const char *path, int engine, int arg3, int arg4) {
    SpriteFiles files;
    Names endings;
    char buffers[4][32];
    int i;
    char *buffer;
    int vram;

    func_ov022_0227436c(arg0);
    endings = data_ov022_0227c83c;
    buffer = buffers[0];
    for (i = 0; i < 4; i++) {
        OS_SPrintf(buffer, data_ov022_0227c8a0, path, endings.names[i]);
        files.paths[i] = buffer;
        buffer += 32;
    }
    vram = engine == 1 ? 1 : 2;
    func_0201b930(&arg0->unk8, &arg0->unkc, arg0->unk10, arg3, arg4 << 9, vram, &files,
                  arg4 > 0 ? 1 : 0, 0x200, &arg0->unk90);
    arg0->unk4 = arg3;
    arg0->unk0 = arg4;
}
