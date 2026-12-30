typedef unsigned int u32;

typedef struct Block {
    u32 start;
    u32 size;
    struct Block *prev;
    struct Block *next;
} Block;

static inline void Block_Remove(Block **list, Block *block) {
    Block *prev = block->prev;
    Block *next = block->next;

    if (prev) {
        prev->next = next;
    } else {
        *list = next;
    }
    if (next) {
        next->prev = prev;
    }
}

static inline void Block_Insert(Block **list, Block *block) {
    if (*list) {
        (*list)->prev = block;
    }
    block->next = *list;
    block->prev = 0;
    *list = block;
}

static inline Block *Block_Take(Block **list) {
    Block *block = *list;

    if (block) {
        *list = block->next;
    }
    return block;
}

static inline void Block_Init(Block *block, u32 start, u32 size) {
    block->start = start;
    block->size = size;
    block->prev = 0;
    block->next = 0;
}

int func_02034900(Block **list, Block **pool, u32 *result, u32 size, u32 align) {
    u32 start;
    u32 total;
    u32 gap;
    Block *found = 0;
    Block *block;

    for (block = *list; block; block = block->next) {
        if (align > 1) {
            start = (block->start + (align - 1)) & ~(align - 1);
            gap = start - block->start;
            total = size + gap;
        } else {
            start = block->start;
            gap = 0;
            total = size;
        }
        if (block->size >= total) {
            found = block;
            break;
        }
    }

    if (found) {
        switch (gap) {
        default: {
            Block *rest = Block_Take(pool);

            if (!rest) {
                break;
            }
            Block_Init(rest, found->start, gap);
            Block_Insert(list, rest);
            /* Fall through once the leading gap has its own block. */
        }
        case 0:
            found->size -= total;
            found->start += total;
            if (found->size == 0) {
                Block_Remove(list, found);
                Block_Insert(pool, found);
            }
            *result = start;
            return 1;
        }
    }
    *result = 0;
    return 0;
}
