typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
    char pad0[8];
    int unk8;
    int unkc;
    unsigned int unk10;
    int unk14;
    u8 unk18;
    u8 unk19;
    u8 unk1a;
    u8 unk1b;
    char pad1c[4];
} Unk0202fa88;

typedef struct {
    char pad0[0x10];
    Unk0202fa88 *unk10;
} Unk020311e8;

extern void *data_021ab74c;
extern char data_021ac2b0[];
extern u16 data_021ac29c;
extern Unk0202fa88 *func_0202fa88(unsigned int id);
extern int func_0202cb2c(int id, int wantSize);
extern void *NNS_FndAllocFromExpHeapEx(void *heap, int requested, int align);
extern int func_02031418(int *romBase, unsigned int id, char *dst, unsigned int size, int offset, int fileOffset);
extern void NNS_FndAppendListObject(void *list, void *object);

Unk0202fa88 *func_020311e8(Unk020311e8 *owner, unsigned int id, int flags) {
    Unk0202fa88 *block;
    int size;

    block = func_0202fa88(id);
    if (block != 0) {
        block->unk18++;
    } else {
        size = func_0202cb2c(id, 1) - 2;
        if (size <= 0) {
            return 0;
        }
        block = NNS_FndAllocFromExpHeapEx(data_021ab74c, size + sizeof(Unk0202fa88), 4);
        if (block == 0) {
            return 0;
        }
        block->unk10 = id;
        block->unk8 = 0;
        block->unk18 = 1;
        block->unk14 = 0;
        block->unk1b = 1;
        block->unk1a = 5;
        block->unkc = size;
        if (flags & 0x8000) {
            if (size != func_02031418(0, id, (char *)(block + 1), size, 0, 0)) {
                return 0;
            }
            block->unk19 = 1;
        } else {
            block->unk19 = 2;
        }
        NNS_FndAppendListObject(data_021ac2b0, block);
        owner->unk10 = block;
    }
    data_021ac29c = 1;
    return block;
}
