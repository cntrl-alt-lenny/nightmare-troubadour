#include "../game/object3d.h"
#include "../game/main_shared.h"

extern void func_02007214(void *p);
extern void NNS_FndFreeToExpHeap(void *heap, void *block);

static inline void FreeBlock(void *block) {
    if (block) {
        func_02007214(block);
        NNS_FndFreeToExpHeap(data_02095644.unk2c, block);
    }
}

int func_0200e938(Model *object) {
    if (!object) {
        return 0;
    }
    FreeBlock(object->materials);
    FreeBlock(object->displayLists);
    FreeBlock(object->nodes);
    FreeBlock(object->matrixNodes);
    FreeBlock(object->drawIndices);
    FreeBlock(object->textures);
    FreeBlock(object->palettes);
    return 1;
}
