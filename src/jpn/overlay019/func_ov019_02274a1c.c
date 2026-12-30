#include "../game/sprite_load.h"
#include "../game/ov019_shared.h"

typedef struct {
    const char *unk0[4];
} Unk_0225a494;

extern const Unk_0225a494 data_ov019_02274bb0;
extern const char data_ov019_02274c70[];

extern int OS_SPrintf(char *dst, const char *format, ...);

void func_ov019_02274a1c(Ov019_0225fd68 *arg0, const char *arg1, int arg2, int arg3, int arg4) {
    char names[4][0x20];
    char *files[4];
    Unk_0225a494 suffixes;
    int mode;
    int i;

    func_ov019_02274b00(arg0);
    suffixes = data_ov019_02274bb0;
    for (i = 0; i < 4; i++) {
        OS_SPrintf(names[i], data_ov019_02274c70, arg1, suffixes.unk0[i]);
        files[i] = names[i];
    }
    mode = arg2 == 1 ? 1 : 2;
    func_0201b930(&arg0->unk8, &arg0->unkc, arg0->unk10, arg3, arg4 << 9, mode, (const SpriteFiles *)files, arg4 > 0 ? 1 : 0, 0x200, &arg0->unk90);
    arg0->unk4 = arg3;
    arg0->unk0 = arg4;
}
