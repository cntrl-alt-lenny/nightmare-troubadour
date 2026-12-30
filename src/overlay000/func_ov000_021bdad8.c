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

extern void *func_020270d8(int id);
extern void *func_ov000_021b9650(int unk0, void *file);
extern int func_ov000_021b92ac(void *arg0);
extern int func_ov000_021bdc9c(Block *block);

int func_ov000_021bdad8(int id, void **out) {
    Block *block;
    Block newBlock;

    for (block = data_ov000_0225a850.unk4; block != 0; block = block->next) {
        if (block->unk4 == id) {
            block->unk6++;
            *out = block->unk0;
            return 1;
        }
    }
    newBlock.unk0 = func_ov000_021b9650(0, func_020270d8(id));
    newBlock.unk4 = id;
    func_ov000_021b92ac(newBlock.unk0);
    func_ov000_021bdc9c(&newBlock);
    *out = newBlock.unk0;
    return 0;
}
