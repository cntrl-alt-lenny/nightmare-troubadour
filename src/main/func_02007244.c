#include "game/memory_clear.h"

typedef unsigned int u32;

typedef struct MemoryBlock {
    void *block;
    u32 group : 8;
    int next : 24;
} MemoryBlock;

typedef struct MemoryState {
    int unk0;
    int unk4;
    int unk8;
    int unkc;
    u32 unk10 : 1;
    u32 unk10_1 : 31;
    int unk14;
    int unk18;
    MemoryBlock unk1c[0x400];
    int unk201c[6];
} MemoryState;

extern MemoryState gMemoryState;

typedef struct HeapInfo {
    char pad0[0x2c];
    void *unk2c;
} HeapInfo;

extern HeapInfo data_02096f64;

extern unsigned int OS_GetArenaLo(unsigned int idx);
extern unsigned int OS_GetArenaHi(unsigned int idx);
extern void *OS_AllocFromArenaLo(unsigned int idx, unsigned int size, unsigned int alignment);
extern void *NNS_FndCreateExpHeapEx(void *address, unsigned int len, unsigned short flags);
extern void func_020075e4(void);
extern unsigned int OS_EnableIrqMask(unsigned int mask);
extern int FS_TryLoadTable(void *buffer, int size);
extern void *NNS_FndAllocFromExpHeapEx(void *heap, int requested, int align);
extern void func_02007564(void *block, int group);

void func_02007244(void) {
    u32 lo, hi, size;
    void *arena;
    void *table;
    int tableSize;

    MI_CpuClear32(&gMemoryState, sizeof(gMemoryState));
    gMemoryState.unk8 = gMemoryState.unkc = -1;
    lo = OS_GetArenaLo(0);
    hi = OS_GetArenaHi(0);
    size = (hi & ~3) - ((lo + 3) & ~3);
    arena = OS_AllocFromArenaLo(0, size, 4);
    data_02096f64.unk2c = NNS_FndCreateExpHeapEx(arena, size, 0);
    func_020075e4();
    OS_EnableIrqMask(0x40000);
    tableSize = FS_TryLoadTable(0, 0);
    table = NNS_FndAllocFromExpHeapEx(data_02096f64.unk2c, tableSize, 4);
    if (table) {
        func_02007564(table, 3);
    }
    FS_TryLoadTable(table, tableSize);
}
