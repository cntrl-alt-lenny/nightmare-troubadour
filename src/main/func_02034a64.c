#include <nnsys/gfd.h>
typedef unsigned int u32;

static inline VramNode *PopNode(VramNode **list) {
    VramNode *node = *list;

    if (node != 0) {
        *list = node->next;
    }
    return node;
}

static inline void PushNode(VramNode **list, VramNode *node) {
    if (*list != 0) {
        (*list)->prev = node;
    }
    node->next = *list;
    node->prev = 0;
    *list = node;
}

int func_02034a64(VramNode **list, VramNode **freeList, u32 a, u32 b) {
    VramNode *node = PopNode(freeList);

    if (node != 0) {
        node->start = a;
        node->size = b;
        node->prev = 0;
        node->next = 0;
        PushNode(list, node);
        return 1;
    }
    return 0;
}
