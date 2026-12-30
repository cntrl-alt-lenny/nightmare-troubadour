typedef unsigned int u32;

typedef struct Node {
    u32 unk0;
    u32 unk4;
    struct Node *prev;
    struct Node *next;
} Node;

typedef struct Unk02034b28 {
    Node *unk0;
    Node *unk4;
    u32 unk8;
    Node *unkC;
    u32 unk10;
} Unk02034b28;

extern Unk02034b28 data_021ad900;
extern Node *data_021ad904;

extern int func_02034900(Node **list, Node **freeList, u32 *addr, u32 size, u32 align);
extern int func_020347a4(Node **list, Node **freeList, u32 a, u32 b);

u32 func_02034f90(u32 bytes, int low, int unusedDirection) {
    u32 addr;
    int result;
    u32 size;

    if (bytes == 0) {
        size = 8;
    } else {
        size = (bytes + 7) & ~7;
    }
    if (size >= 0x7fff8) {
        return 0;
    }
    if (low != 0) {
        result = func_02034900(&data_021ad900.unk0, &data_021ad904, &addr, size, 8);
        if (addr + size > 0x10000) {
            func_020347a4(&data_021ad900.unk0, &data_021ad904, addr, size);
            return 0;
        }
    } else {
        result = func_02034900(&data_021ad900.unk0, &data_021ad904, &addr, size, 16);
    }
    if (result != 0) {
        return ((size >> 3) << 16) | ((addr >> 3) & 0xffff);
    } else {
        return 0;
    }
}
