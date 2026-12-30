#include "../game/library_objects.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 entrySize;
    u16 unk2;
    u8 data[4];
} DictEntries;

typedef struct {
    char pad0[6];
    u16 entriesOffset;
} Dict;

typedef struct {
    u16 flags;
    u16 unk2;
    u8 data[4];
} NodeData;

void func_0203a608(G3dJointResult *result) {
    Dict *dict = gG3dRenderState->nodeDictionary;
    DictEntries *entries = (DictEntries *)((u8 *)dict + dict->entriesOffset);
    NodeData *node = (NodeData *)((u8 *)dict + *(u32 *)&entries->data[entries->entrySize * gG3dRenderState->pc[1]]);
    u32 flags = node->flags;
    u8 *data = node->data;

    if (!(flags & 1)) {
        data += 0xc;
    }
    if (!(flags & 2)) {
        if (flags & 8) {
            data += 4;
        } else {
            data += 0x10;
        }
    }
    gG3dRenderState->jointScaleFunc(result, data, gG3dRenderState->pc, flags);
}
