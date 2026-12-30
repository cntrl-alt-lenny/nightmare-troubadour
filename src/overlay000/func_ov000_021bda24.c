typedef unsigned char u8;

typedef struct Block {
    u8 pad0[0xc];
    struct Block *next;
} Block;

typedef struct {
    int unk0;
    Block *unk4;
} BlockList;

extern BlockList data_ov000_0225a850;
extern void func_ov000_021bdc1c(Block *block);

void func_ov000_021bda24(void) {
    Block *block = data_ov000_0225a850.unk4;

    while (block != 0) {
        Block *next = block->next;

        func_ov000_021bdc1c(block);
        block = next;
    }
}
