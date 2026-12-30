#include "game/sound_load.h"
#include "game/library_objects.h"
#include <nnsys/fnd_heap.h>

typedef unsigned char u8;
typedef unsigned short u16;

extern void *data_021ab74c;
extern FndList data_021ac2b0;
extern u16 data_021ac29c;
extern int func_0202cb2c(int id, int wantSize);
extern int func_02031418(int *romBase, unsigned int id, char *dst, unsigned int size, int offset, int fileOffset);
extern void NNS_FndAppendListObject(void *list, void *object);

SoundBlock *func_020311e8(SoundLoadRequest *owner, unsigned int id, int flags) {
    SoundBlock *block;
    int size;

    block = func_0202fa88(id);
    if (block != 0) {
        block->unk18++;
    } else {
        size = func_0202cb2c(id, 1) - 2;
        if (size <= 0) {
            return 0;
        }
        block = NNS_FndAllocFromExpHeapEx(data_021ab74c, size + sizeof(SoundBlock), 4);
        if (block == 0) {
            return 0;
        }
        block->unk10 = id;
        block->unk8 = 0;
        block->unk18 = 1;
        block->unk14 = 0;
        block->unk1b = 1;
        block->unk1a = 5;
        block->unkc = size;
        if (flags & 0x8000) {
            if (size != func_02031418(0, id, (char *)(block + 1), size, 0, 0)) {
                return 0;
            }
            block->unk19 = 1;
        } else {
            block->unk19 = 2;
        }
        NNS_FndAppendListObject(&data_021ac2b0, block);
        owner->unk10 = block;
    }
    data_021ac29c = 1;
    return block;
}
