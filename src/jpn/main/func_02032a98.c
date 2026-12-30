#include <nnsys/gfd.h>

extern TextureManager data_021ab37c;
extern void func_02032a8c(VramNode **head);
typedef unsigned int u32;

typedef struct Region {
    u32 unk0;
    u32 unk4;
    u32 unk8;
} Region;

typedef struct Unk02093720 {
    Region regions[4];
} Unk02093720;

extern const Unk02093720 data_02091e00;
extern VramNode *data_021ab380;
extern VramNode *data_021ab384;

extern VramNode *func_02032a3c(VramNode *nodes, u32 count);
extern int func_020329c8(VramNode **list, VramNode **freeList, u32 a, u32 b);

static inline void add_region(VramNode **list, u32 addr, u32 size) {
    if (size != 0) {
        func_020329c8(list, &data_021ab384, addr, size);
    }
}

void func_02032a98(void) {
    Unk02093720 table = data_02091e00;
    u32 first = data_021ab37c.compressedBytes;
    u32 half = first >> 1;
    u32 second = data_021ab37c.bytes - (first + half);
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
    func_02032a8c(&data_021ab37c.head);
    func_02032a8c(&data_021ab380);
    data_021ab37c.spare = func_02032a3c(data_021ab37c.work, data_021ab37c.workBytes >> 4);
    add_region(&data_021ab380, 0, table.regions[0].unk8);
    add_region(&data_021ab37c.head, table.regions[0].unk8, table.regions[0].unk4);
    add_region(&data_021ab380, 0x40000, table.regions[2].unk8);
    add_region(&data_021ab37c.head, table.regions[2].unk8 + 0x40000, table.regions[2].unk4);
    add_region(&data_021ab37c.head, 0x60000, table.regions[3].unk4);
    add_region(&data_021ab37c.head, half + 0x20000, table.regions[1].unk4);
}
