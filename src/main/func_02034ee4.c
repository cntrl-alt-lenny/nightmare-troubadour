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

extern Node *func_02034ad8(Node *nodes, u32 count);
extern void func_02034b28(Unk02034b28 *obj);
extern int func_02034a64(Node **list, Node **freeList, u32 a, u32 b);

void func_02034ee4(void) {
    data_021ad900.unk4 = func_02034ad8(data_021ad900.unkC, data_021ad900.unk10 / sizeof(Node));
    func_02034b28(&data_021ad900);
    func_02034a64(&data_021ad900.unk0, &data_021ad904, 0, data_021ad900.unk8);
}
