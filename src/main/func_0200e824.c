typedef struct {
    char pad0[0x2c];
    void *unk2c;
} HeapInfo;

typedef struct TextureTracks {
    int count;
    void **tracks;
} TextureTracks;

extern HeapInfo data_02096f64;

extern void func_02007320(void *p);
extern void NNS_FndFreeToExpHeap(void *heap, void *block);

static inline void FreeBlock(void *block) {
    func_02007320(block);
    NNS_FndFreeToExpHeap(data_02096f64.unk2c, block);
}

int func_0200e824(TextureTracks *list) {
    int i;
    int count;

    if (list != 0) {
        count = list->count;
        for (i = 0; i < count; i++) {
            void *block = list->tracks[i];

            if (block != 0) {
                FreeBlock(block);
            }
        }
        FreeBlock(list->tracks);
        FreeBlock(list);
        return 1;
    }
    return 0;
}
