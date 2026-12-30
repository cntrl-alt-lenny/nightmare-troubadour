#include <nitro/io.h>
#include "../game/gx_dma.h"

typedef unsigned int u32;

typedef struct {
    void *commands;
    u32 size;
} DisplayList;

typedef struct {
    char pad0[0x41];
    char unk41;
    char unk42;
    char pad43;
    int unk44;
    char unk48;
    char unk49;
    char pad4a[0x22];
} ModelNode;

typedef struct Object3d {
    char pad0[4];
    DisplayList *unk4;
    ModelNode *unk8;
    char padc[4];
    char *unk10;
    char pad14[0x48];
    void (*unk5c)(struct Object3d *object, int nodeIndex);
} Object3d;

extern int func_0200bd40(Object3d *object, int index);
extern void MI_SendGXCommand(u32 dmaNo, void *src, u32 size);

void func_0200bc28(Object3d *object, int nodeIndex) {
    int i;
    ModelNode *node;
    int pos, next;
    int listIndex;

    if (!object) {
        return;
    }
    node = &object->unk8[nodeIndex];
    if (!node) {
        return;
    }
    if (node->unk48 > 0 && node->unk44 == 1) {
        pos = node->unk49;
        i = 0;
        next = pos + 1;
        for (; i < node->unk48; i++, pos += 2, next += 2) {
            if (func_0200bd40(object, object->unk10[pos])) {
                listIndex = object->unk10[next];
                MI_SendGXCommand(gGxDmaChannel, object->unk4[listIndex].commands,
                    object->unk4[listIndex].size);
                REG_COLOR = 0x7fff;
            }
        }
    }
    if (node->unk41 != -1) {
        object->unk5c(object, node->unk41);
    }
    if (node->unk42 != -1) {
        object->unk5c(object, node->unk42);
    }
}
