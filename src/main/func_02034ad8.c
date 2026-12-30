typedef unsigned int u32;

typedef struct Node {
    u32 unk0;
    u32 unk4;
    struct Node *prev;
    struct Node *next;
} Node;

Node *func_02034ad8(Node *nodes, u32 count) {
    u32 i;

    for (i = 0; i < count - 1; i++) {
        nodes[i].next = &nodes[i + 1];
        nodes[i + 1].prev = &nodes[i];
    }
    nodes[0].prev = 0;
    (nodes + count - 1)->next = 0;
    return nodes;
}
