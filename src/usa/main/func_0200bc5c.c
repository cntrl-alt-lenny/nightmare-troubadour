#include "../game/object3d.h"
#include "../game/gx_dma.h"

extern int func_0200bd74(Object3d *object, int index);
extern void MI_SendGXCommand(u32 dmaNo, void *src, u32 size);

void func_0200bc5c(Object3d *object, int nodeIndex) {
    int i;
    ModelNode *node;
    int pos, next;
    int listIndex;

    if (!object) {
        return;
    }
    node = &object->model.nodes[nodeIndex];
    if (!node) {
        return;
    }
    if (node->drawCount > 0 && node->unk44 == 1) {
        pos = node->drawStart;
        i = 0;
        next = pos + 1;
        for (; i < node->drawCount; i++, pos += 2, next += 2) {
            if (func_0200bd74(object, (s8)object->model.drawIndices[pos])) {
                listIndex = (s8)object->model.drawIndices[next];
                MI_SendGXCommand(gGxDmaChannel, object->model.displayLists[listIndex].commands,
                    object->model.displayLists[listIndex].size);
                REG_COLOR = 0x7fff;
            }
        }
    }
    if (node->child != -1) {
        object->draw(object, node->child);
    }
    if (node->sibling != -1) {
        object->draw(object, node->sibling);
    }
}
