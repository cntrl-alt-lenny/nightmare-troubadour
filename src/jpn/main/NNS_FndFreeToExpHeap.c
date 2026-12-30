/* NNS_FndFreeToExpHeap: takes the block off the list of used ones and gives its region
 * back to the free ones. */
#include "game/heap_region.h"
#include "../game/heap_ops.h"

extern void GetRegionOfMBlock(HeapRegion *out, FndMBlock *block);
extern int RecycleRegion(FndMBlockList *list, HeapRegion *region);

void NNS_FndFreeToExpHeap(void *heap, void *block) {
    HeapRegion t;
    FndExpHeapBody *body = (FndExpHeapBody *)((char *)heap + 0x24);
    FndMBlock *head = (FndMBlock *)block - 1;

    GetRegionOfMBlock(&t, head);
    RemoveMBlock(&body->usedList, head);
    RecycleRegion(&body->freeList, &t);
}
