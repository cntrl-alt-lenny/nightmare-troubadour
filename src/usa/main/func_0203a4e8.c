#include "../game/library_objects.h"

typedef unsigned char u8;
typedef short s16;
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
    s16 unk2;
    u8 data[4];
} NodeData;

extern u8 data_02062774[][4];
extern u8 data_02062775[][4];
extern u8 data_02062776[][4];
extern u8 data_02062777[][4];
extern void MI_Zero36B(void *dest);

void func_0203a4e8(G3dJointResult *result) {
    int a;
    int b;
    u32 pivot;
    Dict *dict = gG3dRenderState->nodeDictionary;
    DictEntries *entries = (DictEntries *)((u8 *)dict + dict->entriesOffset);
    NodeData *node = (NodeData *)((u8 *)dict + *(u32 *)&entries->data[entries->entrySize * gG3dRenderState->pc[1]]);
    u8 *data = node->data;

    if (!(node->flags & 1)) {
        data += 0xc;
    }
    if (!(node->flags & 2)) {
        if (node->flags & 8) {
            a = ((s16 *)data)[0];
            b = ((s16 *)data)[1];
            pivot = (node->flags & 0xf0) >> 4;
            MI_Zero36B(result->rotation);
            result->rotation[pivot] = (node->flags & 0x100) ? -0x1000 : 0x1000;
            result->rotation[data_02062774[pivot][0]] = a;
            result->rotation[data_02062775[pivot][0]] = b;
            if (node->flags & 0x200) {
                b = -b;
            }
            result->rotation[data_02062776[pivot][0]] = b;
            if (node->flags & 0x400) {
                a = -a;
            }
            result->rotation[data_02062777[pivot][0]] = a;
        } else {
            s16 *m = (s16 *)data;

            result->rotation[0] = node->unk2;
            result->rotation[1] = m[0];
            result->rotation[2] = m[1];
            result->rotation[3] = m[2];
            result->rotation[4] = m[3];
            result->rotation[5] = m[4];
            result->rotation[6] = m[5];
            result->rotation[7] = m[6];
            result->rotation[8] = m[7];
        }
    } else {
        result->flags |= 2;
    }
}
