#include "../game/background_load.h"
#include <nitro/mi.h>
#include "../game/ov005_shared.h"

extern int OS_SPrintf(char *dst, const char *format, ...);
extern void *func_02006cbc(const char *name, int align);
extern void func_02006c94(void *arg0);
extern void *G2S_GetBG3CharPtr(void);
extern char *data_ov005_021be05c[];
extern char data_ov005_021be620[];

int func_ov005_021bc430(Ov005_021c0a94 *arg0, int type) {
    char path[32];
    GraphicsLoadRequest load;
    void *file;

    arg0->unkbc = type;
    if (type != 0) {
        OS_SPrintf(path, data_ov005_021be620, data_ov005_021be05c[type - 1]);
        file = func_02006cbc(path, 4);
        func_0201b948(&load);
        load.file = file;
        load.layer = 8;
        load.map = -1;
        load.tileOffset = (arg0->unkb0 * 4 + 0x1d5) * 32;
        load.paletteOffset = (arg0->unkb0 + 7) * 32;
        GraphicsLoad_Run(&load);
        func_02006c94(file);
    } else {
        MI_CpuClearFast((char *)G2S_GetBG3CharPtr() + (arg0->unkb0 * 4 + 0x1d5) * 32, 0x80);
    }
    return 1;
}
