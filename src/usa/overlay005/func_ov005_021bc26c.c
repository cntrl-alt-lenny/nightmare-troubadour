#include "../game/background_load.h"
#include <nitro/mi.h>
#include "../game/ov005_shared.h"

extern const char *data_ov005_021be038[];
extern char data_ov005_021be5f0[];
extern int OS_SPrintf(char *dst, const char *format, ...);
extern void *func_02006cbc(const char *path, int mode);
extern void func_02006c94(void *arg0);
extern void *G2S_GetBG3CharPtr(void);

int func_ov005_021bc26c(Ov005_021c0a94 *self, int type) {
    self->unkb8 = type;
    if (type != 0) {
        char path[32];
        GraphicsLoadRequest load;
        void *file;

        OS_SPrintf(path, data_ov005_021be5f0, data_ov005_021be038[type - 1]);
        file = func_02006cbc(path, 4);
        func_0201b948(&load);
        load.file = file;
        load.layer = 8;
        load.map = -1;
        load.tileOffset = (self->unkb0 * 4 + 0x1c1) * 32;
        load.paletteOffset = (self->unkb0 + 2) * 32;
        GraphicsLoad_Run(&load);
        func_02006c94(file);
    } else {
        char *dst = (char *)G2S_GetBG3CharPtr() + (self->unkb0 * 4 + 0x1c1) * 32;

        MI_CpuClearFast(dst, 0x80);
    }
    return 1;
}
