#include "game/sound_load.h"
#include "game/library_objects.h"
typedef struct SndWaveArc SndWaveArc;

extern void *data_021ab74c;
extern FndList data_021ac2b0;
extern void NNS_FndRemoveListObject(void *list, void *object);
extern void NNS_FndFreeToExpHeap(void *heap, void *block);
extern void SND_SetWaveDataAddress(SndWaveArc *waveArc, int index, int address);

void func_0202f898(SoundLoadRequest *request) {
    BankWork *work;
    SoundBlock **wave;
    SoundBlock *block;
    SoundBlock *arcBlock;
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
                        NNS_FndRemoveListObject(&data_021ac2b0, block);
                        NNS_FndFreeToExpHeap(data_021ab74c, block);
                        SND_SetWaveDataAddress(waveArc, i, 0);
                    }
                }
                wave++;
            }
        }
    }
    NNS_FndRemoveListObject(&data_021ac2b0, request->unk14);
    NNS_FndFreeToExpHeap(data_021ab74c, request->unk14);
    request->unk14 = 0;
}
