typedef struct {
    char pad0[0x10];
    unsigned int unk10;
    char pad14[0xc];
} Unk0202fa88;

extern char data_021ac2b0[];
extern Unk0202fa88 *func_0202fa88(unsigned int id);
extern void *NNS_SndArcGetFileAddress(unsigned int id);
extern void *NNS_FndGetNextListObject(void *list, void *object);
extern void *NNS_FndGetPrevListObject(void *list, void *object);

Unk0202fa88 *func_0202faec(unsigned int id, Unk0202fa88 *start) {
    Unk0202fa88 *block;

    if (start == 0) {
        return func_0202fa88(id);
    }
    if (!(id & 0x8000000)) {
        block = NNS_SndArcGetFileAddress(id);
        if (block != 0) {
            return block - 1;
        }
    }
    block = start;
    for (;;) {
        block = NNS_FndGetNextListObject(data_021ac2b0, block);
        if (block == 0) {
            break;
        }
        if (block->unk10 == id) {
            return block;
        }
    }
    block = start;
    do {
        block = NNS_FndGetPrevListObject(data_021ac2b0, block);
    } while (block != 0 && block->unk10 != id);
    return block;
}
