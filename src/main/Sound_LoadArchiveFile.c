#include "game/sound_load.h"
#include "game/library_objects.h"
#include <nnsys/fnd_heap.h>

extern void *data_021ab74c;
extern unsigned short data_021ac298;
extern FndList data_021ac2b0;
extern unsigned short data_021ac29c;
extern unsigned int NNS_SndArcGetFileSize(unsigned int id);
extern int func_02031418(int *romBase, unsigned int id, char *dst, unsigned int size, int offset, int fileOffset);
extern void NNS_SndArcSetFileAddress(unsigned int id, void *address);
extern void NNS_FndAppendListObject(void *list, void *object);
extern void func_0203130c(SoundBlock *block);

void *Sound_LoadArchiveFile(int fileId, int type, int flags) {
    SoundBlock *block;
    unsigned int size;
    int state;

    block = func_0202fa88(fileId);
    if (block != 0) {
        block->unk18++;
    } else {
        size = NNS_SndArcGetFileSize(fileId);
        if (size == 0) {
            return 0;
        }
        block = NNS_FndAllocFromExpHeapEx(data_021ab74c, size + sizeof(SoundBlock) + 0x20, 0x20);
        if (block == 0) {
            return 0;
        }
        block->unk10 = fileId;
        block->unk8 = 0;
        block->unk18 = 1;
        block->unk14 = 0;
        block->unk1b = data_021ac298;
        block->unk1a = type;
        block->unkc = size;
        state = 2;
        if (flags & 0x8000) {
            /* the original passes and checks the state here, not the size */
            if (func_02031418(0, fileId, (char *)(block + 1), state, 0, 0) != state) {
                return 0;
            }
            NNS_SndArcSetFileAddress(fileId, (char *)(block + 1));
            state = 1;
        }
        block->unk19 = state;
        NNS_FndAppendListObject(&data_021ac2b0, block);
    }
    data_021ac29c = 1;
    func_0203130c(block);
    return block;
}
