#include <nnsys/fnd_heap.h>
#include "../game/main_shared.h"
#include <nnsys/gfd.h>

typedef unsigned int u32;

extern int func_02032e40(int count);
extern void func_02032dd4(u32 size, u32 sizeFor4x4, void *work, u32 workSize, int e);
extern int func_02033034(int count);
extern void func_02032fd8(unsigned int bytes, void *work, unsigned int workBytes, int useAsDefault);
extern void func_02007458(void *arg0, int arg1);

void func_ov015_022777d4(void) {
    void *plttWork;
    u32 plttSize;
    void *texWork;
    u32 texSize;

    texSize = func_02032e40(0x32);
    texWork = NNS_FndAllocFromExpHeapEx(data_02095644.unk2c, texSize, -4);
    if (texWork != 0) {
        func_02007458(texWork, 0);
    }
    func_02032dd4(0x40000, 0x1c000, texWork, texSize, 1);

    plttSize = func_02033034(0x32);
    plttWork = NNS_FndAllocFromExpHeapEx(data_02095644.unk2c, plttSize, -4);
    if (plttWork != 0) {
        func_02007458(plttWork, 0);
    }
    func_02032fd8(0x10000, plttWork, plttSize, 1);
}
