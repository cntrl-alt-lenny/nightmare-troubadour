#include "../game/ov020_board.h"

void func_ov020_0225717c(Ov020SmallCardCache *cache) {
    int i;

    for (i = 0; i < SMALL_CARD_SLOTS; i++) {
        if (cache->cardIds[i] != 0) {
            cache->ages[i]++;
        }
    }
}
