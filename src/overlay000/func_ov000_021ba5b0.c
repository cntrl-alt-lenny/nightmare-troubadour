typedef struct Node {
    char pad0[0xc];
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

void func_ov000_021ba5b0(void)
{
    Node *node = data_ov000_0225a844;
    Node *next;

    while (node != 0) {
        next = node->unkC;
        func_02007320(node);
        NNS_FndFreeToExpHeap(data_02096f64.unk2c, (int)node);
        node = next;
    }
}
