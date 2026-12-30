#include "game/memory_clear.h"

typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    void *headAlloc;
    void *tailAlloc;
    void *states;
} FndFrmHeapBody;

void *AllocFromTail_frmheap(FndFrmHeapBody *body, u32 size, u32 align) {
    u32 top = (u32)body->tailAlloc;
    u32 p = ~(align - 1) & (top - size);
    u32 n;

    if (p < (u32)body->headAlloc) {
        return 0;
    }
    n = top - p;
    if ((u16)(((u32 *)body)[-1] & 0xff) & 1) {
        MI_CpuClear32((void *)p, n);
    }
    body->tailAlloc = (void *)p;
    return (void *)p;
}
