typedef struct {
    int unk0;
    void *unk4;
} Unk0202f9ccSlot;

typedef struct {
    char pad0[8];
    Unk0202f9ccSlot *unk8;
    int unkc;
    unsigned int unk10;
} Unk0202f9cc;

extern char data_021ac2b0[];
extern void *data_021ab74c;
extern void NNS_SndArcSetFileAddress(unsigned int id, void *address);
extern void NNS_FndRemoveListObject(void *list, void *object);
extern void NNS_FndFreeToExpHeap(void *heap, void *block);

void func_0202f9cc(Unk0202f9cc *block) {
    unsigned int id;
    unsigned int kind;

    if (block->unk8 != 0) {
        block->unk8->unk4 = 0;
        block->unk8 = 0;
    }
    id = block->unk10;
    kind = (id >> 20) & 0xf;
    if (kind != 0xc && kind != 0xd && kind != 6) {
        NNS_SndArcSetFileAddress(id, 0);
    }
    NNS_FndRemoveListObject(data_021ac2b0, block);
    NNS_FndFreeToExpHeap(data_021ab74c, block);
}
