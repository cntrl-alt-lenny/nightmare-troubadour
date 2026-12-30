typedef unsigned short u16;

typedef struct Node {
    int unk0;
    struct Node *child;
    int unk8;
    struct Node *next;
    char pad10[4];
    short id;
    u16 unk16_0 : 1;
    u16 unk16_1 : 1;
} Node;

Node *func_ov006_021bce90(void *self, Node *node, int id) {
    Node *found;

    if (node->id == id) {
        return node;
    }
    if (node->child != 0) {
        found = func_ov006_021bce90(self, node->child, id);
        if (found != 0) {
            return found;
        }
    }
    if (node->next != 0) {
        found = func_ov006_021bce90(self, node->next, id);
        if (found != 0) {
            return found;
        }
    }
    return 0;
}
