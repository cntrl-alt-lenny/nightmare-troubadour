#include "game/sound_load.h"
#include "game/library_objects.h"
extern FndList data_021ac2b0;
extern void *data_021ab74c;
extern void NNS_SndArcSetFileAddress(unsigned int id, void *address);
extern void NNS_FndRemoveListObject(void *list, void *object);
extern void NNS_FndFreeToExpHeap(void *heap, void *block);

void func_0202f9cc(SoundBlock *block) {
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
    NNS_FndRemoveListObject(&data_021ac2b0, block);
    NNS_FndFreeToExpHeap(data_021ab74c, block);
}
