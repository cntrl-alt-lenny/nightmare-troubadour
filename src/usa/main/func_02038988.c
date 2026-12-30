typedef unsigned char u8;
typedef unsigned int u32;

#include "../game/library_objects.h"

extern void func_02038af0(G3dModel *model, u32 index, int value);

void func_02038988(G3dModel *model, int value) {
    u32 i;

    for (i = 0; i < model->materialCount; i++) {
        func_02038af0(model, i, value);
    }
}
