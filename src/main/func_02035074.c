#include <nnsys/gfd.h>
typedef unsigned int u32;

typedef u32 (*PlttVramAllocFunc)(u32 size, int b, int c);
typedef int (*PlttVramFreeFunc)(u32 key);

extern PlttVramAllocFunc gGfdPlttVramAlloc;
extern PlttVramFreeFunc gGfdFreePlttVram;

extern void func_02034ee4(void);
extern u32 func_02034f90(u32 size, int b, int c);
extern int func_02034f38(u32 key);

void func_02035074(u32 bytes, void *work, u32 workBytes, int useAsDefault) {
    data_021ad900.bytes = bytes;
    data_021ad900.work = work;
    data_021ad900.workBytes = workBytes;
    func_02034ee4();
    if (useAsDefault != 0) {
        gGfdPlttVramAlloc = func_02034f90;
        gGfdFreePlttVram = func_02034f38;
    }
}
