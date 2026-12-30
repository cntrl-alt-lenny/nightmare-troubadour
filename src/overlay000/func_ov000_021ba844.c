typedef struct Node {
    char pad0[0xc];
    struct Node *unkC;
} Node;

extern Node *data_ov000_0225a844;

Node *func_ov000_021ba844(void)
{
    Node *node;

    for (node = data_ov000_0225a844; node != 0; node = node->unkC) {
        if (node->unkC == 0)
            return node;
    }
    return 0;
}
