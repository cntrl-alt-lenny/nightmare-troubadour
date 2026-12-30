typedef struct {
    char pad0[0x2c];
    void *unk2c;
} HeapInfo;

typedef struct {
    int unk0;
    int unk4;
    void **curves;
} MatrixTrack;

typedef struct {
    int count;
    MatrixTrack **tracks;
} MatrixTracks;

extern HeapInfo data_02096f64;
extern void func_02007320(void *p);
extern void NNS_FndFreeToExpHeap(void *heap, void *block);

static inline void FreeBlock(void *block) {
    func_02007320(block);
    NNS_FndFreeToExpHeap(data_02096f64.unk2c, block);
}

int func_0200e8c4(MatrixTracks *group) {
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
