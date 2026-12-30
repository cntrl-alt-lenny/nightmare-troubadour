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

typedef struct {
    Node *node;
    int depth;
} NodeEntry;

typedef struct {
    char pad0[0x6c];
    NodeEntry *unk6C;
    char pad70[4];
    int unk74;
} UnkStruct;

int func_ov006_021bc9d8(UnkStruct *self, Node *node, int store, int depth) {
    if (node->id >= 0 || node->child != 0) {
        if (store != 0) {
            NodeEntry *entries = self->unk6C;
            int count = self->unk74;

            entries[count].node = node;
            entries[count].depth = depth;
        }
        self->unk74++;
    }
    if (node->child != 0 && node->unk16_0) {
        func_ov006_021bc9d8(self, node->child, store, depth + 1);
    }
    if (node->next != 0) {
        func_ov006_021bc9d8(self, node->next, store, depth);
    }
    return 1;
}
