#include "game/memory_clear.h"

typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned char u8;

typedef struct HeapRegion {
    u8 *start, *end;
} HeapRegion;

typedef struct FndMBlock {
    u16 signature;
    u16 attribute;
    u32 size;
    struct FndMBlock *prev;
    struct FndMBlock *next;
} FndMBlock;

typedef struct FndMBlockList {
    FndMBlock *head;
    FndMBlock *tail;
} FndMBlockList;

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

u32 func_02033638(FndExpHeap *heap, void *memory, u32 size) {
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
        u8 *oldStart;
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
        region.start = (u8 *)(size + (u32)memory);
        if ((u32)(region.end - region.start) < sizeof(FndMBlock)) {
            region.start = region.end;
        }
        block->size = region.start - (u8 *)memory;
        if ((u32)(region.end - region.start) >= sizeof(FndMBlock)) {
            InsertMBlock(list, InitMBlock((void **)&region, 0x4652), prev);
        }
        FillFreeMemory(heap, oldStart, region.start - oldStart);
    } else {
        HeapRegion region;

        region.start = (u8 *)(size + (u32)memory);
        region.end = (u8 *)(block->size + (u32)(block + 1));
        block->size = size;
        if (!RecycleRegion(list, &region)) {
            block->size = oldSize;
        }
    }
    return block->size;
}
