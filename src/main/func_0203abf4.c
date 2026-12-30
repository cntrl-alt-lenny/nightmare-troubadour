#include "game/library_objects.h"
typedef unsigned char u8;
typedef unsigned int u32;

extern void func_0203ad5c(G3dModel *model, u32 index, u32 value);

void func_0203abf4(G3dModel *model, int value) {
    u32 i;

    for (i = 0; i < model->materialCount; i++) {
        func_0203ad5c(model, i, value);
    }
}
