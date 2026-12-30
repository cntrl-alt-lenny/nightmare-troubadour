#include "game/model_resources.h"
typedef unsigned short u16;
typedef unsigned int u32;

void *func_0203adf4(G3dFileHeader *header, int index) {
    u32 *offsets = (u32 *)((char *)header + header->unkC);

    return (char *)header + offsets[index];
}
