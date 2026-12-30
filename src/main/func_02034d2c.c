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

extern int func_020347a4(Node **list, Node **freeList, u32 a, u32 b);

int func_02034d2c(u32 key) {
    u32 addr = (key & 0xffff) << 3;
    u32 size = ((key & 0x7fff0000) >> 16) << 4;
    u32 kind = (key & 0x80000000) >> 31;
    int result;

    if (size != 0) {
        if (kind != 0) {
            result = func_020347a4(&data_021ad8e8, &data_021ad8ec, addr, size);
        } else {
            result = func_020347a4(&data_021ad8e4, &data_021ad8ec, addr, size);
        }
        if (result != 0) {
            return 0;
        }
        return 1;
    }
    return 2;
}
