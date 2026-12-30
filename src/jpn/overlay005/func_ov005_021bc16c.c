#include "../game/background_load.h"
#include <nitro/mi.h>
#include "../game/ov005_shared.h"

extern const char *data_ov005_021bde40[];
extern char data_ov005_021be428[];
extern int OS_SPrintf(char *dst, const char *format, ...);
extern void *func_02006c8c(const char *name, int align);
extern void func_02006c64(void *arg0);
extern void *G2S_GetBG3CharPtr(void);

int func_ov005_021bc16c(Ov005_021c0a94 *self, int type) {
    char path[32];
    GraphicsLoadRequest load;

    self->unkbc = type + 0x16;
    if (type != 0) {
        void *file;

        OS_SPrintf(path, data_ov005_021be428, data_ov005_021bde40[type - 1]);
        file = func_02006c8c(path, 4);
        func_0201b900(&load);
        load.file = file;
        load.layer = 8;
        load.map = -1;
        load.tileOffset = (self->unkb0 * 4 + 0x1d5) * 32;
        load.paletteOffset = (self->unkb0 + 7) * 32;
        GraphicsLoad_Run(&load);
        func_02006c64(file);
    } else {
        char *dst = (char *)G2S_GetBG3CharPtr() + (self->unkb0 * 4 + 0x1d5) * 32;

        MI_CpuClearFast(dst, 0x80);
    }
    return 1;
}
