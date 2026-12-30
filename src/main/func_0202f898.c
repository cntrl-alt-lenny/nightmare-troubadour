typedef struct {
    int unk0;
    void *unk4;
} Unk0202f9ccSlot;

typedef struct {
    char pad0[8];
    Unk0202f9ccSlot *unk8;
    int unkc;
    unsigned int unk10;
    char pad14[4];
    unsigned char unk18;
    char pad19[7];
} Unk0202f9cc;

typedef struct {
    char pad0[0xe];
    unsigned short unke;
    short unk10;
    char pad12[2];
    Unk0202f9cc *unk14[1];
} BankWork;

typedef struct {
    char pad0[0x14];
    Unk0202f9cc *unk14;
    unsigned int unk18[8];
    Unk0202f9cc *unk38[8];
    unsigned char unk58;
    unsigned char unk59;
    char unk5a;
} Unk0202f798;

typedef struct SndWaveArc SndWaveArc;

extern void *data_021ab74c;
extern char data_021ac2b0[];
extern Unk0202f9cc *func_0202fa88(unsigned int id);
extern void NNS_FndRemoveListObject(void *list, void *object);
extern void NNS_FndFreeToExpHeap(void *heap, void *block);
extern void SND_SetWaveDataAddress(SndWaveArc *waveArc, int index, int address);

void func_0202f898(Unk0202f798 *request) {
    BankWork *work;
    Unk0202f9cc **wave;
    Unk0202f9cc *block;
    Unk0202f9cc *arcBlock;
    SndWaveArc *waveArc;
    int i;

    if (request->unk14 == 0) {
        return;
    }
    if (request->unk58 & 0x80) {
        work = (BankWork *)(request->unk14 + 1);
        wave = work->unk14;
        arcBlock = func_0202fa88(work->unke);
        if (arcBlock == 0) {
            return;
        }
        request->unk14->unk18--;
        if (request->unk14->unk18 == 0) {
            waveArc = (SndWaveArc *)(arcBlock + 1);
            i = -1;
            while (++i < work->unk10) {
                block = *wave;
                if (block != 0) {
                    block->unk18--;
                    if (block->unk18 == 0) {
                        if (block->unk8 != 0) {
                            block->unk8->unk4 = 0;
                            block->unk8 = 0;
                        }
                        NNS_FndRemoveListObject(data_021ac2b0, block);
                        NNS_FndFreeToExpHeap(data_021ab74c, block);
                        SND_SetWaveDataAddress(waveArc, i, 0);
                    }
                }
                wave++;
            }
        }
    }
    NNS_FndRemoveListObject(data_021ac2b0, request->unk14);
    NNS_FndFreeToExpHeap(data_021ab74c, request->unk14);
    request->unk14 = 0;
}
