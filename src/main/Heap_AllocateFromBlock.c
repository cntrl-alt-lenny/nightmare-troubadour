#include "game/heap_region.h"
#include "game/library_objects.h"
#include "game/memory_clear.h"

typedef unsigned short u16;
typedef unsigned int u32;

extern void GetRegionOfMBlock(HeapRegion *out, FndMBlock *p);
extern FndMBlock *RemoveMBlock(FndMBlockList *list, FndMBlock *block);
extern FndMBlock *InitMBlock(void **region, int signature);
extern FndMBlock *InsertMBlock(FndMBlockList *head, FndMBlock *block, FndMBlock *previous);

void *Heap_AllocateFromBlock(FndExpHeapBody *h, FndMBlock *n, void *address, u32 size, u16 flag) {
    HeapRegion left, right, used;
    FndMBlock *prev, *b;
    u32 base, count;
    u16 pad;
    u32 group;

    GetRegionOfMBlock(&left, n);
    base = (u32)address - sizeof(FndMBlock);
    right.end = left.end;
    left.end = base;
    right.start = size + (u32)address;
    prev = RemoveMBlock(&h->freeList, n);
    if (left.end - left.start < sizeof(FndMBlock)) {
        left.end = left.start;
    } else {
        prev = InsertMBlock(&h->freeList, InitMBlock((void **)&left, FND_MBLOCK_FREE), prev);
    }
    if (right.end - right.start < sizeof(FndMBlock)) {
        right.start = right.end;
    } else {
        InsertMBlock(&h->freeList, InitMBlock((void **)&right, FND_MBLOCK_FREE), prev);
    }
    count = right.start - left.end;
    if ((u16)(((FndHeapHead *)h)[-1].flags & 0xff) & 1) {
        MI_CpuClear32((void *)left.end, count);
    }
    used.start = base;
    used.end = right.start;
    b = InitMBlock((void **)&used, 0x5544);
    b->attribute &= ~0x8000;
    b->attribute |= (flag & 1) << 15;
    pad = (u32)b - left.end;
    b->attribute &= ~0x7f00;
    b->attribute |= (pad & 0x7f) << 8;
    group = h->groupId & 0xff;
    b->attribute &= ~0xff;
    b->attribute |= group;
    InsertMBlock(&h->usedList, b, h->usedList.tail);
    return address;
}
