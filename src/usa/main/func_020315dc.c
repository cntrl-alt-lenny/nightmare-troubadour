#include "game/heap_region.h"
#include "../game/library_objects.h"
#include <nitro/mi.h>

typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned char u8;

typedef struct FndExpHeap {
    u8 pad0[0x20];
    u32 flags;
    FndMBlockList freeList;
    FndMBlockList usedList;
} FndExpHeap;

extern void GetRegionOfMBlock(HeapRegion *out, FndMBlock *p);
extern FndMBlock *RemoveMBlock(FndMBlockList *list, FndMBlock *block);
extern FndMBlock *InitMBlock(void **region, int signature);
extern FndMBlock *InsertMBlock(FndMBlockList *head, FndMBlock *block, FndMBlock *previous);
extern int RecycleRegion(FndMBlockList *h, HeapRegion *r);

static inline void FillFreeMemory(FndExpHeap *heap, void *address, u32 size) {
    if ((u16)(heap->flags & 0xff) & 1) {
        MI_CpuClear32(address, size);
    }
}

static inline FndMBlockList *GetFreeList(FndExpHeap *heap) {
    return &heap->freeList;
}

static inline FndMBlock *GetMBlock(void *memory) {
    return (FndMBlock *)memory - 1;
}

u32 func_020315dc(FndExpHeap *heap, void *memory, u32 size) {
    FndMBlock *next;
    u32 oldSize;
    FndMBlockList *list = GetFreeList(heap);
    FndMBlock *block = GetMBlock(memory);
    oldSize = block->size;

    size = (size + 3) & ~3;
    if (size == oldSize) {
        return size;
    }
    if (size > oldSize) {
        u8 *end = (u8 *)(oldSize + (u32)(block + 1));
        HeapRegion region;
        u32 oldStart;
        FndMBlock *prev;

        for (next = list->head; next; next = next->next) {
            if ((u8 *)next == end) {
                break;
            }
        }
        if (!next || size > oldSize + sizeof(FndMBlock) + next->size) {
            return 0;
        }
        GetRegionOfMBlock(&region, next);
        prev = RemoveMBlock(list, next);
        oldStart = region.start;
        region.start = (size + (u32)memory);
        if ((u32)(region.end - region.start) < sizeof(FndMBlock)) {
            region.start = region.end;
        }
        block->size = region.start - (u32)memory;
        if ((u32)(region.end - region.start) >= sizeof(FndMBlock)) {
            InsertMBlock(list, InitMBlock((void **)&region, 0x4652), prev);
        }
        FillFreeMemory(heap, (void *)oldStart, region.start - oldStart);
    } else {
        HeapRegion region;

        region.start = (size + (u32)memory);
        region.end = (block->size + (u32)(block + 1));
        block->size = size;
        if (!RecycleRegion(list, &region)) {
            block->size = oldSize;
        }
    }
    return block->size;
}
