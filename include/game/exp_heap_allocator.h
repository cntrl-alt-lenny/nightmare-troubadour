#ifndef GAME_EXP_HEAP_ALLOCATOR_H_
#define GAME_EXP_HEAP_ALLOCATOR_H_

typedef struct Allocator Allocator;

typedef struct {
    char unk00[0x8];
} ExpHeapAllocatorFunctions;

struct Allocator {
    const ExpHeapAllocatorFunctions *functions;
    void *heap;
    int align, state;
};

extern const ExpHeapAllocatorFunctions gExpHeapAllocatorFunctions;
extern void *AllocatorAllocForExpHeap(Allocator *allocator, int size);
extern void AllocatorFreeForExpHeap(Allocator *allocator, void *block);

#endif
