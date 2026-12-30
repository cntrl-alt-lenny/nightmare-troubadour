typedef struct Node {
    int (*unk0)(void *);
    void *unk4;
    struct Node *unk8;
    struct Node *unkC;
} Node;

extern Node *data_ov000_0225a844;
extern int func_ov000_021ba73c(Node *node);

void func_ov000_021ba600(void)
{
    Node *node = data_ov000_0225a844;
    Node *next;

    while (node != 0) {
        if (node->unk0(node->unk4) != 0) {
            next = node->unkC;
            func_ov000_021ba73c(node);
            node = next;
        } else {
            node = node->unkC;
        }
    }
}
