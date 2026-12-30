/* A negative alignment requests a block from the end of the heap. */
#include "../game/heap_ops.h"
#include <nnsys/fnd_heap.h>

void *NNS_FndAllocFromExpHeapEx(void *heap, unsigned int requested, int align) {
    int size = requested;

    if (size == 0) {
        size = 1;
    }
    size = (size + 3) & ~3;
    if (align >= 0) {
        return AllocFromHead_expheap(heap, size, align);
    } else {
        return AllocFromTail_expheap(heap, size, -align);
    }
}
