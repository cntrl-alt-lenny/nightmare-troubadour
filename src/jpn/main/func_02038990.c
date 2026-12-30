#include "../game/library_objects.h"
typedef unsigned char u8;
typedef unsigned int u32;

extern void func_02038af8(G3dModel *model, u32 index, int value);

void func_02038990(G3dModel *model, int value) {
    u32 i;

    for (i = 0; i < model->materialCount; i++) {
        func_02038af8(model, i, value);
    }
}
