typedef struct {
    int unk0[32];
    int unk80[32];
} SmallCardCache;

void func_ov020_02259348(SmallCardCache *cache) {
    int i;

    for (i = 0; i < 32; i++) {
        if (cache->unk0[i] != 0) {
            cache->unk80[i]++;
        }
    }
}
