typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    char unk0[16];
} Item;

typedef struct {
    char pad0[0xa];
    u16 unkA;
} Header;

Item *func_0203b1bc(Header *header, u32 index) {
    Item *items = (Item *)((u8 *)header + header->unkA);

    return &items[index];
}
