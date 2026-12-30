#include "game/memory_clear.h"

typedef struct Model {
    unsigned char pad0[0x30];
} Model;

typedef struct Object3d {
    Model model;
    unsigned char pad30[0x38];
    unsigned int used : 1;
    unsigned char pad6c[0xcfc];
} Object3d;

extern Object3d data_02117d28[0x80];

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
