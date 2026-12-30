#include "../game/ov020_shared.h"

extern int func_02027090(int cardId);

Ov020_02276474 *func_ov020_022740e4(int cardId) {
    Ov020_02276474 *entry = data_0206a390;
    int id = func_02027090(cardId);

    for (; entry->id >= 0; entry++) {
        if (entry->id == id) {
            return entry;
        }
    }
    return 0;
}
