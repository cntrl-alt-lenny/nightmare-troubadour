#include <nitro/mi.h>
#include "../game/object3d.h"

Object3d *func_0200acc0(void) {
    int i;
    for (i = 0; i < 0x80; i++) {
        if (!data_02116468[i].used) {
            MI_CpuClear32(&data_02116468[i], sizeof(Object3d));
            return &data_02116468[i];
        }
    }
    return 0;
}
