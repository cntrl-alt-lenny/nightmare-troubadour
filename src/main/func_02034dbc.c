typedef unsigned int u32;

typedef struct Node {
    u32 unk0;
    u32 unk4;
    struct Node *prev;
    struct Node *next;
} Node;

extern Node *data_021ad8e4;
extern Node *data_021ad8e8;
extern Node *data_021ad8ec;

extern int func_02034a44(Node **list, Node **freeList, u32 *addr, u32 size);

u32 func_02034dbc(u32 size, int kind, int c) {
    u32 addr;
    u32 bytes;
    u32 offset;
    u32 units;
    int result;

    if (size == 0) {
        bytes = 0x10;
    } else {
        bytes = (size + 0xf) & ~0xf;
    }
    if (bytes >= 0x7fff0) {
        return 0;
    }
    if (kind != 0) {
        result = func_02034a44(&data_021ad8e8, &data_021ad8ec, &addr, bytes);
    } else {
        result = func_02034a44(&data_021ad8e4, &data_021ad8ec, &addr, bytes);
    }
    if (result == 0) {
        return 0;
    }
    offset = addr >> 3;
    units = bytes >> 4;
    return (units << 16) | (offset & 0xffff) | (kind << 31);
}
