typedef struct {
    int cardIds[32];
    int ages[32];
} Ov020SmallCardCache;

extern int func_ov020_02259454(void *cache, int tileSlot, int cardId);

int func_ov020_02259378(Ov020SmallCardCache *cache, int cardId) {
    int i;
    int oldest = 0;

    if (cardId == 0) {
        return 0x10000;
    }
    for (i = 0; i < 32; i++) {
        if (cardId == cache->cardIds[i]) {
            cache->ages[i] = 0;
            return ((i + 1) << 10) + 0x10000;
        }
    }
    for (i = 0; i < 32; i++) {
        if (cache->cardIds[i] == 0) {
            break;
        }
        if (cache->ages[i] > cache->ages[oldest]) {
            oldest = i;
        }
    }
    if (i == 32) {
        i = oldest;
    }
    cache->cardIds[i] = cardId;
    cache->ages[i] = 0;
    return func_ov020_02259454(cache, i + 1, cardId);
}
