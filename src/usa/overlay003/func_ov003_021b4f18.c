#include "../game/ov003_shared.h"
#include "../game/background_load.h"
#include <nitro/mi.h>
#include "../game/graphics_file.h"

extern const char *data_ov003_021b7778[];
extern const char data_ov003_021b79cc[];
extern int OS_SPrintf(char *dst, const char *format, ...);
extern void *func_02006cbc(const char *name, int align);
extern void func_02006c94(void *arg0);
extern void *G2_GetBG3CharPtr(void);

int func_ov003_021b4f18(Ov003_021bb224 *self, int index) {
    if (self->unk94 != index) {
        self->unk94 = index;
        if (index != 0) {
            char path[32];
            GraphicsLoadRequest load;
            GraphicsFile *file;

            OS_SPrintf(path, data_ov003_021b79cc, data_ov003_021b7778[index - 1]);
            file = func_02006cbc(path, 4);
            func_0201b948(&load);
            load.file = file;
            load.layer = 3;
            load.map = -1;
            load.tileOffset = 0x18e0;
            load.paletteOffset = 0x60;
            GraphicsLoad_Run(&load);
            func_02006c94(file);
        } else {
            MI_CpuClearFast((char *)G2_GetBG3CharPtr() + 0x18e0, 0x80);
        }
    }
    return 1;
}
