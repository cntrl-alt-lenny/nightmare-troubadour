#include "../game/ov020_card_tables.h"

int func_ov020_022200fc(unsigned int card) {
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
