#include "../game/model_resources.h"
typedef unsigned short u16;
typedef unsigned int u32;

void *func_02038ca8(G3dFileHeader *header, int index) {
    u32 *offsets = (u32 *)((char *)header + header->unkC);

    return (char *)header + offsets[index];
}
