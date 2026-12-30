#include "../game/background_load.h"
#include <nitro/mi.h>
#include "../game/ov005_shared.h"

extern const char *data_ov005_021be020[];
extern char data_ov005_021be608[];
extern int OS_SPrintf(char *dst, const char *format, ...);
extern void *func_02006cbc(const char *name, int align);
extern void func_02006c94(void *arg0);
extern void *G2S_GetBG3CharPtr(void);

int func_ov005_021bc34c(Ov005_021c0a94 *self, int type) {
    char path[32];
    GraphicsLoadRequest load;

    self->unkbc = type + 0x16;
    if (type != 0) {
        void *file;

        OS_SPrintf(path, data_ov005_021be608, data_ov005_021be020[type - 1]);
        file = func_02006cbc(path, 4);
        func_0201b948(&load);
        load.file = file;
        load.layer = 8;
        load.map = -1;
        load.tileOffset = (self->unkb0 * 4 + 0x1d5) * 32;
        load.paletteOffset = (self->unkb0 + 7) * 32;
        GraphicsLoad_Run(&load);
        func_02006c94(file);
    } else {
        char *dst = (char *)G2S_GetBG3CharPtr() + (self->unkb0 * 4 + 0x1d5) * 32;

        MI_CpuClearFast(dst, 0x80);
    }
    return 1;
}
