#include <nnsys/gfd.h>
typedef unsigned int u32;

VramNode *func_02032a7c(VramNode *nodes, u32 count) {
    u32 i;

    for (i = 0; i < count - 1; i++) {
        nodes[i].next = &nodes[i + 1];
        nodes[i + 1].prev = &nodes[i];
    }
    nodes[0].prev = 0;
    (nodes + count - 1)->next = 0;
    return nodes;
}
