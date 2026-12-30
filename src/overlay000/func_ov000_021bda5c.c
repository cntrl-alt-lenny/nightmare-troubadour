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
extern int func_ov000_021bdc1c(Block *block);

void func_ov000_021bda5c(int id) {
    Block *block;

    for (block = data_ov000_0225a850.unk4; block != 0; block = block->next) {
        if (block->unk4 == id) {
            block->unk6--;
            if (block->unk6 == 0) {
                func_ov000_021bdc1c(block);
            }
            return;
        }
    }
}
