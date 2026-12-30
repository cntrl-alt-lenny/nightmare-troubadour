#include "../game/model_resources.h"
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

void *func_02038fd4(G3dPatternResource *res, u32 index) {
    G3dDictEntries *entries = (G3dDictEntries *)((u8 *)&res->dict + res->dict.entriesOffset);

    return &entries->data[entries->entrySize * index];
}
