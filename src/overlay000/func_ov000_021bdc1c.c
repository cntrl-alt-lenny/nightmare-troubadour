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

typedef struct {
    char pad0[0x2c];
    char *unk2C;
} Heaps;

extern List data_ov000_0225a850;
extern Heaps data_02096f64;
extern int func_ov000_021b90b4(void *arg);
extern void func_02007320(Node *node);
extern void NNS_FndFreeToExpHeap(char *o, int p);

int func_ov000_021bdc1c(Node *node) {
    List *list = &data_ov000_0225a850;
    Node *prev = node->unkC;
    Node *next = node->unk8;

    if (prev != 0) {
        if (next != 0) {
            prev->unk8 = next;
            next->unkC = prev;
        } else {
            list->unk4 = prev;
            prev->unk8 = 0;
        }
    } else if (next != 0) {
        next->unkC = 0;
    } else {
        list->unk4 = 0;
    }
    func_ov000_021b90b4(node->unk0);
    func_02007320(node);
    NNS_FndFreeToExpHeap(data_02096f64.unk2C, (int)node);
    return 1;
}
