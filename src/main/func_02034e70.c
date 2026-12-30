#include <nnsys/gfd.h>
typedef unsigned int u32;

typedef u32 (*AllocFunc)(u32 size, int b, int c);
typedef int (*FreeFunc)(u32 key);

extern AllocFunc gNNS_GfdTexVramAllocFunc;
extern FreeFunc gGfdFreeTexVramFunc;

extern void func_02034b34(void);
extern u32 func_02034dbc(u32 size, int b, int c);
extern int func_02034d2c(u32 key);

void func_02034e70(u32 a, u32 b, void *c, u32 d, int setDefault) {
    data_021ad8e4.bytes = a;
    data_021ad8e4.compressedBytes = b;
    data_021ad8e4.work = c;
    data_021ad8e4.workBytes = d;
    func_02034b34();
    if (setDefault != 0) {
        gNNS_GfdTexVramAllocFunc = func_02034dbc;
        gGfdFreeTexVramFunc = func_02034d2c;
    }
}
