#include "../game/library_objects.h"
#include "../game/sprite_cell.h"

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
