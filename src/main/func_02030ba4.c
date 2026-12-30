typedef struct {
    void *head;
    void *tail;
    unsigned short count;
    unsigned short linkOffset;
} FndList;

typedef struct {
    char pad0[8];
    void *unk8;
    int unkc;
    unsigned int unk10;
    int unk14;
    unsigned char unk18;
    unsigned char unk19;
    unsigned char unk1a;
    unsigned char unk1b;
    char pad1c[4];
    char unk20[0x40];
} Block;

typedef struct {
    unsigned short unk0;
    unsigned short unk2;
    char pad4[4];
} Unk021ab734;

typedef struct {
    unsigned int unk0;
} StrmInfo;

extern Unk021ab734 *data_021ab734;
extern void *data_021ab74c;
extern unsigned short data_021ac298;
extern FndList data_021ac2b0;
extern unsigned short data_021ac29c;
extern void *func_020408b0(int idx);
extern Block *func_0202fa88(unsigned int id);
extern void *NNS_FndAllocFromExpHeapEx(void *heap, int requested, int align);
extern int func_02031418(int *romBase, unsigned int id, char *dst, unsigned int size, int offset, int fileOffset);
extern void NNS_SndArcSetFileAddress(unsigned int id, void *address);
extern void NNS_FndAppendListObject(void *list, void *object);
extern void func_0203130c(Block *block);

int func_02030ba4(void *player, int soundNo, int flags) {
    Block *block;
    unsigned int id;

    id = ((StrmInfo *)func_020408b0(data_021ab734[soundNo & 0xffff].unk2))->unk0;
    block = func_0202fa88(id);
    if (block != 0) {
        block->unk18++;
    } else {
        block = NNS_FndAllocFromExpHeapEx(data_021ab74c, sizeof(Block), 4);
        if (block == 0) {
            return 0;
        }
        block->unk10 = id;
        block->unk8 = 0;
        block->unk18 = 1;
        block->unk14 = 0;
        block->unk1b = data_021ac298;
        block->unk1a = 4;
        block->unkc = 0x40;
        block->unk19 = 1;
        if (flags & 0x8000) {
            if (func_02031418(0, id, block->unk20, 0x40, 0, 0) != 0x40) {
                return 0;
            }
            NNS_SndArcSetFileAddress(id, block->unk20);
            block->unk19 = 1;
        } else {
            block->unk19 = 2;
        }
        NNS_FndAppendListObject(&data_021ac2b0, block);
    }
    func_0203130c(block);
    data_021ac29c = 1;
    return 1;
}
