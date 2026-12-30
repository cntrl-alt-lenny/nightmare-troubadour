#include "game/main_shared.h"
#include "game/memory_clear.h"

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

extern void *NNS_FndAllocFromExpHeapEx(void *heap, int requested, int align);
extern void func_02007564(void *block, int group);

struct Menu;

Node *func_ov006_021bcfac(struct Menu *unusedMenu) {
    Node *node = NNS_FndAllocFromExpHeapEx(data_02096f64.unk2c, sizeof(Node), 4);

    if (node != 0) {
        func_02007564(node, 0);
    }
    MI_CpuClear32(node, sizeof(Node));
    return node;
}
