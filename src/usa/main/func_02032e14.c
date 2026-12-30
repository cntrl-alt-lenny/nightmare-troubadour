#include <nnsys/gfd.h>

extern TextureManager data_021ab47c;
typedef unsigned int u32;

typedef u32 (*AllocFunc)(u32 size, int b, int c);
typedef int (*FreeFunc)(u32 key);

extern AllocFunc gNNS_GfdTexVramAllocFunc;
extern FreeFunc gGfdFreeTexVramFunc;

extern void func_02032ad8(void);
extern u32 func_02032d60(u32 size, int b, int c);
extern int func_02032cd0(u32 key);

void func_02032e14(u32 a, u32 b, void *c, u32 d, int setDefault) {
    data_021ab47c.bytes = a;
    data_021ab47c.compressedBytes = b;
    data_021ab47c.work = c;
    data_021ab47c.workBytes = d;
    func_02032ad8();
    if (setDefault != 0) {
        gNNS_GfdTexVramAllocFunc = func_02032d60;
        gGfdFreeTexVramFunc = func_02032cd0;
    }
}
