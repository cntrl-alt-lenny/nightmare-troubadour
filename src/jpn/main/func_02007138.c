#include <nnsys/fnd_heap.h>
#include <nitro/mi.h>
#include "../game/main_shared.h"
#include "../game/memory.h"

extern unsigned int OS_GetArenaLo(unsigned int idx);
extern unsigned int OS_GetArenaHi(unsigned int idx);
extern void *OS_AllocFromArenaLo(unsigned int idx, unsigned int size, unsigned int alignment);
extern void *NNS_FndCreateExpHeapEx(void *address, unsigned int len, unsigned short flags);
extern void func_020074d8(void);
extern unsigned int OS_EnableIrqMask(unsigned int mask);
extern int FS_TryLoadTable(void *buffer, int size);
extern void func_02007458(void *block, int group);

void func_02007138(void) {
    u32 lo, hi, size;
    void *arena;
    void *table;
    int tableSize;

    MI_CpuClear32(&data_02093644, sizeof(data_02093644));
    data_02093644.unk08 = data_02093644.unk0c = -1;
    lo = OS_GetArenaLo(0);
    hi = OS_GetArenaHi(0);
    size = (hi & ~3) - ((lo + 3) & ~3);
    arena = OS_AllocFromArenaLo(0, size, 4);
    data_02095644.unk2c = NNS_FndCreateExpHeapEx(arena, size, 0);
    func_020074d8();
    OS_EnableIrqMask(0x40000);
    tableSize = FS_TryLoadTable(0, 0);
    table = NNS_FndAllocFromExpHeapEx(data_02095644.unk2c, tableSize, 4);
    if (table) {
        func_02007458(table, 3);
    }
    FS_TryLoadTable(table, tableSize);
}
