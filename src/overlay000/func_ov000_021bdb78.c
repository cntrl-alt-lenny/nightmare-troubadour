typedef unsigned char u8;
typedef unsigned short u16;

typedef struct Block {
    void *unk0;
    u16 unk4;
    u8 unk6;
    u8 pad7[5];
    struct Block *next;
} Block;

typedef struct {
    int unk0;
    Block *unk4;
} BlockList;

extern BlockList data_ov000_0225a850;

int func_ov000_021bdb78(int id) {
    Block *block;

    for (block = data_ov000_0225a850.unk4; block != 0; block = block->next) {
        if (block->unk4 == id && block->unk6 != 0) {
            return 1;
        }
    }
    return 0;
}
