#include "../game/ov003_shared.h"
#include "../game/background_load.h"
#include <nitro/mi.h>
#include "../game/graphics_file.h"

extern const char *data_ov003_021b75b4[];
extern const char data_ov003_021b7804[];
extern int OS_SPrintf(char *dst, const char *format, ...);
extern void *func_02006c8c(const char *name, int align);
extern void func_02006c64(void *arg0);
extern void *G2_GetBG3CharPtr(void);

int func_ov003_021b4ee4(Ov003_021bb224 *self, int index) {
    if (self->unk98 != index + 0x16) {
        self->unk98 = index + 0x16;
        if (index != 0) {
            char path[32];
            GraphicsLoadRequest load;
            GraphicsFile *file;

            OS_SPrintf(path, data_ov003_021b7804, data_ov003_021b75b4[index - 1]);
            file = func_02006c8c(path, 4);
            func_0201b900(&load);
            load.file = file;
            load.layer = 3;
            load.map = -1;
            load.tileOffset = 0x1960;
            load.paletteOffset = 0x80;
            GraphicsLoad_Run(&load);
            func_02006c64(file);
        } else {
            MI_CpuClearFast((char *)G2_GetBG3CharPtr() + 0x1960, 0x80);
        }
    }
    return 1;
}
