#include <nitro/mi.h>
#include "../game/object3d.h"

Object3d *func_0200ac8c(void) {
    int i;
    for (i = 0; i < 0x80; i++) {
        if (!data_0211636c[i].used) {
            MI_CpuClear32(&data_0211636c[i], sizeof(Object3d));
            return &data_0211636c[i];
        }
    }
    return 0;
}
