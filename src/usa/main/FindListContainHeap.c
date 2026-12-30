#include "../game/heap_ops.h"

FndList *FindListContainHeap(void *key) {
    FndList *root = &gRootHeapList;
    FndHeapHead *heap;

    heap = FindContainHeap(root, key);
    if (heap != 0) {
        root = &heap->children;
    }
    return root;
}
