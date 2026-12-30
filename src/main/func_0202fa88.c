typedef struct {
    char pad0[0x10];
    unsigned int unk10;
    char pad14[0xc];
} Unk0202fa88;

extern char data_021ac2b0[];
extern void *NNS_SndArcGetFileAddress(unsigned int id);
extern void *NNS_FndGetNextListObject(void *list, void *object);

Unk0202fa88 *func_0202fa88(unsigned int id) {
    Unk0202fa88 *block;

    if (!(id & 0x8000000)) {
        block = NNS_SndArcGetFileAddress(id);
        if (block != 0) {
            return block - 1;
        }
    }
    block = 0;
    do {
        block = NNS_FndGetNextListObject(data_021ac2b0, block);
    } while (block != 0 && block->unk10 != id);
    return block;
}
