#include "../game/sound_load.h"
#include "../game/library_objects.h"
extern FndList data_021aa6e8;
extern void *NNS_SndArcGetFileAddress(unsigned int id);
extern void *NNS_FndGetNextListObject(void *list, void *object);

SoundBlock *func_0202f580(unsigned int id) {
    SoundBlock *block;

    if (!(id & 0x8000000)) {
        block = NNS_SndArcGetFileAddress(id);
        if (block != 0) {
            return block - 1;
        }
    }
    block = 0;
    do {
        block = NNS_FndGetNextListObject(&data_021aa6e8, block);
    } while (block != 0 && block->unk10 != id);
    return block;
}
