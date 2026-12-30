typedef struct {
    unsigned int card;
    void (*function)(int player, int card, int filter);
} CardListHandler;

extern const CardListHandler gOv020_CardListHandlers[];

int func_ov020_0222225c(unsigned int card) {
    int lo = 0;
    int hi = 0xb9;

    while (lo < hi) {
        int mid = (lo + hi) / 2;
        if (gOv020_CardListHandlers[mid].card < card) {
            lo = mid + 1;
        } else {
            hi = mid;
        }
    }
    if (card != gOv020_CardListHandlers[lo].card) {
        return -1;
    }
    return lo;
}
