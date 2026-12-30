#include <nitro/mi.h>
#include "../game/object3d.h"

extern void func_0200a0f0(void);

void func_0200eb44(void) {
    MI_CpuClear32(data_02116468, sizeof(data_02116468));
    func_0200a0f0();
}
