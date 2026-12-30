#include "../game/main_shared.h"

typedef struct {
    int unk0;
    int unk4;
    void **curves;
} MatrixTrack;

typedef struct {
    int count;
    MatrixTrack **tracks;
} MatrixTracks;

extern void func_02007214(void *p);
extern void NNS_FndFreeToExpHeap(void *heap, void *block);

static inline void FreeBlock(void *block) {
    func_02007214(block);
    NNS_FndFreeToExpHeap(data_02095644.unk2c, block);
}

int func_0200e6d0(MatrixTracks *group) {
    int i;
    int j;
    int count;

    if (group != 0) {
        count = group->count;
        for (i = 0; i < count; i++) {
            for (j = 0; j < 5; j++) {
                void *curve = group->tracks[i]->curves[j];

                if (curve != 0) {
                    FreeBlock(curve);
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
