#include "game/memory_clear.h"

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

extern HeapInfo data_02096f64;
extern void *NNS_FndAllocFromExpHeapEx(void *heap, int requested, int align);
extern void func_02007564(void *block, int group);
extern Node *data_ov000_0225a844;
extern Node *func_ov000_021ba844(void);

Node *func_ov000_021ba7b4(int (*callback)(void *), void *arg)
{
    Node **head = &data_ov000_0225a844;
    Node *node;
    Node *last;

    node = NNS_FndAllocFromExpHeapEx(data_02096f64.unk2c, sizeof(Node), 4);
    if (node != 0)
        func_02007564(node, 0);
    last = func_ov000_021ba844();
    MI_CpuClear32(node, sizeof(Node));
    if (last != 0) {
        last->unkC = node;
        node->unk8 = last;
    } else {
        *head = node;
        node->unk8 = 0;
    }
    node->unk0 = callback;
    node->unk4 = arg;
    return node;
}
