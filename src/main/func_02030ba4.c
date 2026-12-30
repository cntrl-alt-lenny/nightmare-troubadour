#include "game/sound_load.h"
#include "game/library_objects.h"
#include <nnsys/fnd_heap.h>

typedef struct {
    unsigned int unk0;
} StrmInfo;

extern void *data_021ab74c;
extern unsigned short data_021ac298;
extern FndList data_021ac2b0;
extern unsigned short data_021ac29c;
extern void *NNS_SndArcGetStrmInfo(int idx);
extern int func_02031418(int *romBase, unsigned int id, char *dst, unsigned int size, int offset, int fileOffset);
extern void NNS_SndArcSetFileAddress(unsigned int id, void *address);
extern void NNS_FndAppendListObject(void *list, void *object);
extern void func_0203130c(SoundBlock *block);

int func_02030ba4(void *player, int soundNo, int flags) {
    SoundBlock *block;
    unsigned int id;

    id = ((StrmInfo *)NNS_SndArcGetStrmInfo(data_021ab734[soundNo & 0xffff].unk2))->unk0;
    block = func_0202fa88(id);
    if (block != 0) {
        block->unk18++;
    } else {
        block = NNS_FndAllocFromExpHeapEx(data_021ab74c, sizeof(SoundBlock) + 0x40, 4);
        if (block == 0) {
            return 0;
        }
        block->unk10 = id;
        block->unk8 = 0;
        block->unk18 = 1;
        block->unk14 = 0;
        block->unk1b = data_021ac298;
        block->unk1a = 4;
        block->unkc = 0x40;
        block->unk19 = 1;
        if (flags & 0x8000) {
            if (func_02031418(0, id, (char *)(block + 1), 0x40, 0, 0) != 0x40) {
                return 0;
            }
            NNS_SndArcSetFileAddress(id, (char *)(block + 1));
            block->unk19 = 1;
        } else {
            block->unk19 = 2;
        }
        NNS_FndAppendListObject(&data_021ac2b0, block);
    }
    func_0203130c(block);
    data_021ac29c = 1;
    return 1;
}
