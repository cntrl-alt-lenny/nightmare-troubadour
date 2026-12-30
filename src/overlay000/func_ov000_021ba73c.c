typedef struct Node {
    int (*unk0)(void *);
    void *unk4;
    struct Node *unk8;
    struct Node *unkC;
} Node;

typedef struct {
    char pad0[0x2c];
    char *unk2c;
} HeapInfo;

extern Node *data_ov000_0225a844;
extern HeapInfo data_02096f64;
extern void func_02007320(void *p);
extern void NNS_FndFreeToExpHeap(char *o, int p);

int func_ov000_021ba73c(Node *node)
{
    Node **head = &data_ov000_0225a844;
    Node *next = node->unkC;
    Node *prev = node->unk8;

    if (next != 0) {
        if (prev != 0) {
            next->unk8 = prev;
            prev->unkC = next;
        } else {
            *head = next;
            next->unk8 = 0;
        }
    } else {
        if (prev != 0)
            prev->unkC = 0;
        else
            *head = 0;
    }
    func_02007320(node);
    NNS_FndFreeToExpHeap(data_02096f64.unk2c, (int)node);
    return 1;
}
