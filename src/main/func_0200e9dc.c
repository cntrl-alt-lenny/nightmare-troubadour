#include "game/ov000_object.h"

typedef struct {
    char pad0[0x2c];
    void *unk2c;
} HeapInfo;

typedef struct {
    int unk0;
    int unk4;
    int unk8;
    void **curves;
} ColourTrack;

typedef struct {
    int count;
    ColourTrack **tracks;
} ColourTracks;

extern HeapInfo data_02096f64;
extern void func_02007320(Ov000TextureNode *p);
extern void NNS_FndFreeToExpHeap(void *heap, void *block);

static inline void FreeBlock(void *block) {
    func_02007320(block);
    NNS_FndFreeToExpHeap(data_02096f64.unk2c, block);
}

int func_0200e9dc(ColourTracks *group) {
    int i;
    int j;
    int count;

    if (group != 0) {
        count = group->count;
        for (i = 0; i < count; i++) {
            for (j = 0; j < 13; j++) {
                void *cell = group->tracks[i]->curves[j];

                if (cell != 0) {
                    FreeBlock(cell);
                }
            }
            if (group->tracks[i]->curves != 0) {
                FreeBlock(group->tracks[i]->curves);
            }
            if (group->tracks[i] != 0) {
                FreeBlock(group->tracks[i]);
            }
        }
        FreeBlock(group->tracks);
        FreeBlock(group);
        return 1;
    }
    return 0;
}
