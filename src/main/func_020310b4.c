#include "game/sound_load.h"
#include "game/library_objects.h"
#include <nnsys/fnd_heap.h>

extern void *data_021ab74c;
extern FndList data_021ac2b0;
extern unsigned short data_021ac29c;
extern void *SND_GetWaveDataAddress(SndWaveArc *waveArc, int index);
extern int func_02031418(int *romBase, unsigned int id, char *dst, unsigned int size, int offset, int fileOffset);
extern void NNS_FndAppendListObject(void *list, void *object);

SoundBlock *func_020310b4(SoundBlock *block, SndWaveArc *waveArc, int waveArcNo, unsigned int waveNo, int flags) {
    unsigned int id;
    void *address;
    int state;
    SndWaveArc *row;
    int size;
    int offset;

    id = waveArcNo | (waveNo << 6) | 0x8d00000;
    if (block == 0 && (address = SND_GetWaveDataAddress(waveArc, waveNo)) != 0) {
        block = (SoundBlock *)address - 1;
        block->unk18++;
    } else {
        /* the archive moved on by waveCount + waveNo words, so that waveOffset[0] and [1] are this
         * wave's offset and the next one's */
        row = (SndWaveArc *)((unsigned int *)waveArc + (waveArc->waveCount + waveNo));
        offset = row->waveOffset[0];
        size = (waveNo < waveArc->waveCount - 1 ? row->waveOffset[1] : waveArc->fileSize) - offset;
        if (block == 0) {
            block = NNS_FndAllocFromExpHeapEx(data_021ab74c, size + sizeof(SoundBlock), 0x20);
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
