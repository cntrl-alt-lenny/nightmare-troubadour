#include <nnsys/gfd.h>

extern PaletteManager data_021ab498;
typedef unsigned int u32;

typedef u32 (*PlttVramAllocFunc)(u32 size, int b, int c);
typedef int (*PlttVramFreeFunc)(u32 key);

extern PlttVramAllocFunc gGfdPlttVramAlloc;
extern PlttVramFreeFunc gGfdFreePlttVram;

extern void func_02032e88(void);
extern u32 func_02032f34(u32 size, int b, int c);
extern int func_02032edc(u32 key);

void func_02033018(u32 bytes, void *work, u32 workBytes, int useAsDefault) {
    data_021ab498.bytes = bytes;
    data_021ab498.work = work;
    data_021ab498.workBytes = workBytes;
    func_02032e88();
    if (useAsDefault != 0) {
        gGfdPlttVramAlloc = func_02032f34;
        gGfdFreePlttVram = func_02032edc;
    }
}
