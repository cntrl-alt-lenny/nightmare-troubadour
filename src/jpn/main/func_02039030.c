#include "../game/model_resources.h"
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

G3dResName *func_02039030(G3dPatternResource *header, u32 index) {
    G3dResName *items = (G3dResName *)((u8 *)header + header->paletteNames);

    return &items[index];
}
