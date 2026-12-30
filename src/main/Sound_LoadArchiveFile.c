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
    char unk20[0x20];
} Block;

extern void *data_021ab74c;
extern unsigned short data_021ac298;
extern FndList data_021ac2b0;
extern unsigned short data_021ac29c;
extern Block *func_0202fa88(unsigned int id);
extern unsigned int NNS_SndArcGetFileSize(unsigned int id);
extern void *NNS_FndAllocFromExpHeapEx(void *heap, int requested, int align);
extern int func_02031418(int *romBase, unsigned int id, char *dst, unsigned int size, int offset, int fileOffset);
extern void NNS_SndArcSetFileAddress(unsigned int id, void *address);
extern void NNS_FndAppendListObject(void *list, void *object);
extern void func_0203130c(Block *block);

void *Sound_LoadArchiveFile(int fileId, int type, int flags) {
    Block *block;
    unsigned int size;
    int state;

    block = func_0202fa88(fileId);
    if (block != 0) {
        block->unk18++;
    } else {
        size = NNS_SndArcGetFileSize(fileId);
        if (size == 0) {
            return 0;
        }
        block = NNS_FndAllocFromExpHeapEx(data_021ab74c, size + sizeof(Block), 0x20);
        if (block == 0) {
            return 0;
        }
        block->unk10 = fileId;
        block->unk8 = 0;
        block->unk18 = 1;
        block->unk14 = 0;
        block->unk1b = data_021ac298;
        block->unk1a = type;
        block->unkc = size;
        state = 2;
        if (flags & 0x8000) {
            /* the original passes and checks the state here, not the size */
            if (func_02031418(0, fileId, block->unk20, state, 0, 0) != state) {
                return 0;
            }
            NNS_SndArcSetFileAddress(fileId, block->unk20);
            state = 1;
        }
        block->unk19 = state;
        NNS_FndAppendListObject(&data_021ac2b0, block);
    }
    data_021ac29c = 1;
    func_0203130c(block);
    return block;
}
