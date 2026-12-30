typedef struct {
    void *head;
    void *tail;
    unsigned short count;
    unsigned short linkOffset;
} FndList;

typedef struct {
    void *prev;
    void *next;
} FndLink;

typedef struct {
    unsigned int signature;
    FndLink link;
    FndList children;
    void *start;
    void *end;
    unsigned int optionWord;
} FndHeapHead;

extern int data_021ad8c4;
extern FndList gRootHeapList;
extern void NNS_FndInitList(FndList *p, unsigned short v);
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
    if (data_021ad8c4 == 0) {
        NNS_FndInitList(&gRootHeapList, 4);
        data_021ad8c4 = 1;
    }
    NNS_FndAppendListObject(FindListContainHeap(heap), heap);
}
