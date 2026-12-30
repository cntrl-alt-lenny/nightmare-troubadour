#include <nnsys/gfd.h>
typedef unsigned int u32;

typedef struct {
    u32 start;
    u32 end;
} Range;

static inline void Block_Remove(VramNode **list, VramNode *block) {
    VramNode *prev = block->prev;
    VramNode *next = block->next;

    if (prev) {
        prev->next = next;
    } else {
        *list = next;
    }
    if (next) {
        next->prev = prev;
    }
}

static inline void Block_Insert(VramNode **list, VramNode *block) {
    if (*list) {
        (*list)->prev = block;
    }
    block->next = *list;
    block->prev = 0;
    *list = block;
}

static inline VramNode *Block_Take(VramNode **list) {
    VramNode *block = *list;

    if (block) {
        *list = block->next;
    }
    return block;
}

static inline int Block_Add(VramNode **list, VramNode **pool, const Range *range) {
    VramNode *block = Block_Take(pool);

    if (!block) {
        return 0;
    }
    block->start = range->start;
    block->size = range->end - range->start;
    block->prev = 0;
    block->next = 0;
    Block_Insert(list, block);
    return 1;
}

int func_020347a4(VramNode **list, VramNode **pool, u32 start, u32 size) {
    Range range;
    Range merged;
    const Range *region = &range;
    VramNode *block;
    VramNode *next;

    range.start = start;
    range.end = start + size;
    merged = range;

    for (block = *list; block; block = next) {
        next = block->next;
        if (block->start == region->end) {
            merged.end = block->start + block->size;
            Block_Remove(list, block);
            Block_Insert(pool, block);
        }
        if (region->start == block->start + block->size) {
            merged.start = block->start;
            Block_Remove(list, block);
            Block_Insert(pool, block);
        }
    }

    return Block_Add(list, pool, &merged);
}
