typedef unsigned int u32;

typedef struct Node {
    u32 unk0;
    u32 unk4;
    struct Node *prev;
    struct Node *next;
} Node;

static inline Node *PopNode(Node **list) {
    Node *node = *list;

    if (node != 0) {
        *list = node->next;
    }
    return node;
}

static inline void PushNode(Node **list, Node *node) {
    if (*list != 0) {
        (*list)->prev = node;
    }
    node->next = *list;
    node->prev = 0;
    *list = node;
}

int func_02034a64(Node **list, Node **freeList, u32 a, u32 b) {
    Node *node = PopNode(freeList);

    if (node != 0) {
        node->unk0 = a;
        node->unk4 = b;
        node->prev = 0;
        node->next = 0;
        PushNode(list, node);
        return 1;
    }
    return 0;
}
