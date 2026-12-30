#include "game/memory_clear.h"
#include "game/object3d.h"

extern void func_0200a278(void);

void func_0200ecf8(void) {
    MI_CpuClear32(data_02117d28, sizeof(data_02117d28));
    func_0200a278();
}
