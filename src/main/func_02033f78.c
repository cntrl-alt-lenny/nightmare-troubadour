#include "game/memory_clear.h"

typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    void *headAlloc;
    void *tailAlloc;
    void *states;
} FndFrmHeapBody;

void *func_02033f78(FndFrmHeapBody *body, u32 size, u32 align) {
    u32 bottom = (u32)body->headAlloc;
    u32 p = ~(align - 1) & ((align - 1) + bottom);
    u32 end = size + p;
    u32 n;

    if (end > (u32)body->tailAlloc) {
        return 0;
    }
    n = end - bottom;
    if ((u16)(((u32 *)body)[-1] & 0xff) & 1) {
        MI_CpuClear32(body->headAlloc, n);
    }
    body->headAlloc = (void *)end;
    return (void *)p;
}
