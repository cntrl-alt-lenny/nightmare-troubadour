typedef struct Node {
    void *unk0;
    int unk4;
    struct Node *unk8;
    struct Node *unkC;
} Node;

typedef struct {
    int unk0;
    Node *unk4;
} List;

extern List data_ov000_0225a850;

Node *func_ov000_021bdd38(void)
{
    Node *node;

    for (node = data_ov000_0225a850.unk4; node != 0; node = node->unkC) {
        if (node->unkC == 0)
            return node;
    }
    return 0;
}
