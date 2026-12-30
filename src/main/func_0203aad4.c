typedef unsigned char u8;
typedef unsigned int u32;

#include "game/library_objects.h"

extern void func_0203ac3c(G3dModel *model, u32 index, int value);

void func_0203aad4(G3dModel *model, int value) {
    u32 i;

    for (i = 0; i < model->materialCount; i++) {
        func_0203ac3c(model, i, value);
    }
}
