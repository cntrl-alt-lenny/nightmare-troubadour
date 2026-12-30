#include <nitro/mi.h>
#include "../game/object3d.h"

extern void func_0200a0bc(void);

void func_0200eb04(void) {
    MI_CpuClear32(data_0211636c, sizeof(data_0211636c));
    func_0200a0bc();
}
