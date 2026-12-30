#include "game/memory_clear.h"
#include "game/object3d.h"

Object3d *func_0200ae48(void) {
    int i;
    for (i = 0; i < 0x80; i++) {
        if (!data_02117d28[i].used) {
            MI_CpuClear32(&data_02117d28[i], sizeof(Object3d));
            return &data_02117d28[i];
        }
    }
    return 0;
}
