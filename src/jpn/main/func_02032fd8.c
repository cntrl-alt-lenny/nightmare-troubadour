#include <nnsys/gfd.h>

extern PaletteManager data_021ab398;
typedef unsigned int u32;

typedef u32 (*PlttVramAllocFunc)(u32 size, int b, int c);
typedef int (*PlttVramFreeFunc)(u32 key);

extern PlttVramAllocFunc gGfdPlttVramAlloc;
extern PlttVramFreeFunc gGfdFreePlttVram;

extern void func_02032e48(void);
extern u32 func_02032ef4(u32 size, int b, int c);
extern int func_02032e9c(u32 key);

void func_02032fd8(u32 bytes, void *work, u32 workBytes, int useAsDefault) {
    data_021ab398.bytes = bytes;
    data_021ab398.work = work;
    data_021ab398.workBytes = workBytes;
    func_02032e48();
    if (useAsDefault != 0) {
        gGfdPlttVramAlloc = func_02032ef4;
        gGfdFreePlttVram = func_02032e9c;
    }
}
