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
} Block;

typedef struct {
    char pad0[8];
    unsigned int unk8;
    char padc[0x2c];
    unsigned int unk38;
    unsigned int unk3c[1];
} SndWaveArc;

extern void *data_021ab74c;
extern FndList data_021ac2b0;
extern unsigned short data_021ac29c;
extern void *SND_GetWaveDataAddress(SndWaveArc *waveArc, int index);
extern void *NNS_FndAllocFromExpHeapEx(void *heap, int requested, int align);
extern int func_02031418(int *romBase, unsigned int id, char *dst, unsigned int size, int offset, int fileOffset);
extern void NNS_FndAppendListObject(void *list, void *object);

Block *func_020310b4(Block *block, SndWaveArc *waveArc, int waveArcNo, unsigned int waveNo, int flags) {
    unsigned int id;
    void *address;
    int state;
    SndWaveArc *row;
    int size;
    int offset;

    id = waveArcNo | (waveNo << 6) | 0x8d00000;
    if (block == 0 && (address = SND_GetWaveDataAddress(waveArc, waveNo)) != 0) {
        block = (Block *)address - 1;
        block->unk18++;
    } else {
        /* the archive moved on by unk38 + waveNo words, so that unk3c[0] and [1] are this
         * wave's offset and the next one's */
        row = (SndWaveArc *)((unsigned int *)waveArc + (waveArc->unk38 + waveNo));
        offset = row->unk3c[0];
        size = (waveNo < waveArc->unk38 - 1 ? row->unk3c[1] : waveArc->unk8) - offset;
        if (block == 0) {
            block = NNS_FndAllocFromExpHeapEx(data_021ab74c, size + sizeof(Block), 0x20);
            if (block == 0) {
                return 0;
            }
        }
        block->unk10 = id;
        block->unk8 = 0;
        block->unk18 = 1;
        block->unk14 = offset;
        block->unk1b = 0;
        block->unk1a = 6;
        block->unkc = size;
        state = 2;
        if (flags & 0x8000) {
            /* the original passes the state here, not the id */
            if (size != func_02031418(0, state,(char *)(block + 1), size, 0, offset)) {
                return 0;
            }
            state = 1;
        }
        block->unk19 = state;
        NNS_FndAppendListObject(&data_021ac2b0, block);
    }
    data_021ac29c = 1;
    return block;
}
