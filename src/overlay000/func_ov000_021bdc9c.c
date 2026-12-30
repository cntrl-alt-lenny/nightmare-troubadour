#include "game/memory_clear.h"

typedef struct {
    char pad0[0x2c];
    char *unk2c;
} HeapInfo;

extern HeapInfo data_02096f64;
extern void *NNS_FndAllocFromExpHeapEx(void *heap, int requested, int align);
extern void func_02007564(void *block, int group);

typedef struct Node {
    void *unk0;
    unsigned short unk4;
    unsigned char unk6;
    unsigned char pad7;
    struct Node *unk8;
    struct Node *unkC;
} Node;

typedef struct {
    int unk0;
    Node *unk4;
} List;

typedef struct {
    void *unk0;
    unsigned short unk4;
} BlockSource;

extern List data_ov000_0225a850;
extern Node *func_ov000_021bdd38(void);

Node *func_ov000_021bdc9c(BlockSource *source)
{
    List *list = &data_ov000_0225a850;
    Node *last;
    Node *node;

    node = NNS_FndAllocFromExpHeapEx(data_02096f64.unk2c, sizeof(Node), 4);
    if (node != 0)
        func_02007564(node, 0);
    last = func_ov000_021bdd38();
    MI_CpuClear32(node, sizeof(Node));
    if (last != 0) {
        last->unkC = node;
        node->unk8 = last;
    } else {
        list->unk4 = node;
        node->unk8 = 0;
    }
    node->unk0 = source->unk0;
    node->unk4 = source->unk4;
    node->unk6 = 1;
    return node;
}
