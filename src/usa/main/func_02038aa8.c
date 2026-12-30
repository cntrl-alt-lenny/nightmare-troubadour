#include "../game/library_objects.h"
typedef unsigned char u8;
typedef unsigned int u32;

extern void func_02038c10(G3dModel *model, u32 index, u32 value);

void func_02038aa8(G3dModel *model, int value) {
    u32 i;

    for (i = 0; i < model->materialCount; i++) {
        func_02038c10(model, i, value);
    }
}
