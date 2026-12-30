#include <nnsys/gfd.h>
typedef unsigned int u32;

typedef struct Region {
    u32 unk0;
    u32 unk4;
    u32 unk8;
} Region;

typedef struct Unk02093720 {
    Region regions[4];
} Unk02093720;

extern const Unk02093720 data_02093720;
extern VramNode *data_021ad8e8;
extern VramNode *data_021ad8ec;

extern VramNode *func_02034ad8(VramNode *nodes, u32 count);
extern int func_02034a64(VramNode **list, VramNode **freeList, u32 a, u32 b);

static inline void add_region(VramNode **list, u32 addr, u32 size) {
    if (size != 0) {
        func_02034a64(list, &data_021ad8ec, addr, size);
    }
}

void func_02034b34(void) {
    Unk02093720 table = data_02093720;
    u32 first = data_021ad8e4.compressedBytes;
    u32 half = first >> 1;
    u32 second = data_021ad8e4.bytes - (first + half);
    u32 i;
    u32 size;

    for (i = 0; i < 4; i++) {
        if ((i == 0 || i == 2) && table.regions[i].unk0 != 0 && first != 0) {
            size = table.regions[i].unk0;
            if (size > first) {
                size = first;
            }
            table.regions[i].unk8 += size;
            table.regions[i].unk0 -= size;
            first -= size;
        }
    }
    table.regions[1].unk0 -= half;
    for (i = 0; i < 4; i++) {
        if (table.regions[i].unk0 != 0 && second != 0) {
            size = table.regions[i].unk0;
            if (size > second) {
                size = second;
            }
            table.regions[i].unk4 += size;
            table.regions[i].unk0 -= size;
            second -= size;
        }
    }
    func_02034b28(&data_021ad8e4.head);
    func_02034b28(&data_021ad8e8);
    data_021ad8e4.spare = func_02034ad8(data_021ad8e4.work, data_021ad8e4.workBytes >> 4);
    add_region(&data_021ad8e8, 0, table.regions[0].unk8);
    add_region(&data_021ad8e4.head, table.regions[0].unk8, table.regions[0].unk4);
    add_region(&data_021ad8e8, 0x40000, table.regions[2].unk8);
    add_region(&data_021ad8e4.head, table.regions[2].unk8 + 0x40000, table.regions[2].unk4);
    add_region(&data_021ad8e4.head, 0x60000, table.regions[3].unk4);
    add_region(&data_021ad8e4.head, half + 0x20000, table.regions[1].unk4);
}
