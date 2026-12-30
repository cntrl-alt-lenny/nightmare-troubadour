typedef struct {
    unsigned int src;
    unsigned int size;
} G2dCellTransfer;

typedef struct {
    unsigned int maxSize;
    G2dCellTransfer *cells; /* one per cell */
} G2dCellTransferData;

typedef struct G2dCellBank {
    unsigned short cellCount;
    unsigned short flags;
    unsigned char *cells;
    int unk08;
    G2dCellTransferData *transfer;
} G2dCellBank;

typedef struct SpriteCell {
    unsigned short partCount;
    unsigned short unk2;
    void *parts;
} SpriteCell;

extern int GetPtrOamArrayHead_(G2dCellBank *bank);
extern void *NNS_G2dGetCellDataByIdx(G2dCellBank *table, unsigned int index);

/* Turns the offsets in the loaded cell bank into pointers. */
void NNS_G2dUnpackNCE(G2dCellBank *h) {
    int base;
    unsigned short i;

    h->cells += (int)h;
    base = GetPtrOamArrayHead_(h);
    for (i = 0; i < h->cellCount; i++) {
        SpriteCell *it = NNS_G2dGetCellDataByIdx(h, i);

        it->parts = (void *)((int)it->parts + base);
    }
    if (h->transfer != 0) {
        G2dCellTransferData *transfer;

        h->transfer = (G2dCellTransferData *)((int)h->transfer + (int)h);
        transfer = h->transfer;
        transfer->cells = (G2dCellTransfer *)((int)transfer->cells + (int)transfer);
        h->transfer = transfer;
    }
}
