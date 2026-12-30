#include "../game/sound_load.h"
#include "../game/heap_ops.h"
extern FndList data_021aa6e8;
extern void *NNS_SndArcGetFileAddress(unsigned int id);
extern void *NNS_FndGetNextListObject(void *list, void *object);

SoundBlock *func_0202f5e4(unsigned int id, SoundBlock *start) {
    SoundBlock *block;

    if (start == 0) {
        return func_0202f580(id);
    }
    if (!(id & 0x8000000)) {
        block = NNS_SndArcGetFileAddress(id);
        if (block != 0) {
            return block - 1;
        }
    }
    block = start;
    for (;;) {
        block = NNS_FndGetNextListObject(&data_021aa6e8, block);
        if (block == 0) {
            break;
        }
        if (block->unk10 == id) {
            return block;
        }
    }
    block = start;
    do {
        block = NNS_FndGetPrevListObject(&data_021aa6e8, block);
    } while (block != 0 && block->unk10 != id);
    return block;
}
