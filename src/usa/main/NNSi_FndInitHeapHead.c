#include <nnsys/fnd.h>
#include "../game/library_objects.h"

extern int data_021ab45c;
extern FndList *FindListContainHeap(void *key);
extern void NNS_FndAppendListObject(void *list, void *object);

void NNSi_FndInitHeapHead(FndHeapHead *heap, unsigned int signature, void *start, void *end,
    unsigned short flags) {
    heap->signature = signature;
    heap->start = start;
    heap->end = end;
    heap->optionWord = 0;
    heap->optionWord &= ~0xff;
    heap->optionWord |= flags & 0xff;
    NNS_FndInitList(&heap->children, 4);
    if (data_021ab45c == 0) {
        NNS_FndInitList(&gRootHeapList, 4);
        data_021ab45c = 1;
    }
    NNS_FndAppendListObject(FindListContainHeap(heap), heap);
}
